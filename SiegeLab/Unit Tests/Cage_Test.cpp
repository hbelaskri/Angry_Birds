#include "pch.h"

#include <cstdint>
#include <vector>

#include "CageBlock.h"
#include "DamageSystem.h"
#include "AudioFeedback.h"
#include "EntityId.h"
#include "IAudioCommands.h"
#include "Launcher.h"
#include "Projectile.h"
#include "SceneObjects.h"
#include "StandardProjectile.h"
#include "collision_event_generator.h"
#include "physics_world.h"

namespace
{

constexpr cyclone::real kStep = 1.0f / 60.0f;
const EntityId kProjectileId{40u, 0u};
const EntityId kCubeId{41u, 0u};

physics::CollisionEvent MakeEnter(EntityId _first, EntityId _second,
                                  cyclone::real _speed)
{
  physics::CollisionEvent event;
  event.type = physics::CollisionEventType::kEnter;
  event.first = _first;
  event.second = _second;
  event.impact_speed = _speed;
  return event;
}

// Compte tous les evenements publies par le monde physique.
class EventCounter : public physics::ICollisionListener
{
 public:
  void OnCollision(const physics::CollisionEvent&) override { ++count; }
  int count = 0;
};

// Remplace les vrais sons : compte les commandes recues.
class SoundCounter : public IAudioCommands
{
 public:
  void PlayShot() override { ++shots; }
  void PlayImpact() override { ++impacts; }
  void PlayCageBreak() override { ++breaks; }
  void PlayWin() override { ++wins; }
  void PlayLose() override { ++loses; }
  int shots = 0;
  int impacts = 0;
  int breaks = 0;
  int wins = 0;
  int loses = 0;
};

void AddGround(physics::PhysicsWorld& _world, cyclone::CollisionPlane& _ground)
{
  _ground.direction = cyclone::Vector3(0.0f, 1.0f, 0.0f);
  _ground.offset = 0.0f;
  _world.RegisterPlane(_ground);
}

}  // namespace

TEST(Cage, CA01_BelowThresholdDoesNotBreak)
{
  SceneObjects scene;
  const EntityId cage = scene.createEntity<CageBlock>();
  DamageSystem damage(&scene);
  damage.AddCage(cage, CageBlock::kBreakThreshold);

  damage.OnCollision(MakeEnter(kProjectileId, cage, 2.9f));

  EXPECT_NE(scene.get(cage), nullptr);
  EXPECT_EQ(scene.pendingRemovals(), 0u);
  EXPECT_EQ(damage.GetBreakCount(), 0);
}

TEST(Cage, CA02_AtOrAboveThresholdBreaks)
{
  SceneObjects scene;
  const EntityId cage = scene.createEntity<CageBlock>();
  DamageSystem damage(&scene);
  damage.AddCage(cage, CageBlock::kBreakThreshold);

  damage.OnCollision(MakeEnter(kProjectileId, cage, 3.0f));
  EXPECT_EQ(scene.pendingRemovals(), 1u);
  EXPECT_EQ(damage.GetBreakCount(), 1);

  damage.OnCollision(MakeEnter(kProjectileId, cage, 5.0f));
  EXPECT_EQ(scene.pendingRemovals(), 1u);
  EXPECT_EQ(damage.GetBreakCount(), 1);
}

TEST(Cage, CA03_RestingContactIsNotDamage)
{
  SceneObjects scene;
  const EntityId cage = scene.createEntity<CageBlock>();
  DamageSystem damage(&scene);
  damage.AddCage(cage, CageBlock::kBreakThreshold);
  physics::CollisionEventGenerator generator;
  physics::ContactSnapshot contact;
  contact.first = kCubeId;
  contact.second = cage;
  contact.closing_speed = 0.02f;
  int event_count = 0;

  for (std::uint64_t step = 1; step <= 120; ++step)
  {
    for (const physics::CollisionEvent& event :
         generator.ProcessStep({contact}, step, true))
    {
      damage.OnCollision(event);
      ++event_count;
    }
  }
  EXPECT_EQ(event_count, 0);
  EXPECT_NE(scene.get(cage), nullptr);
  EXPECT_EQ(scene.pendingRemovals(), 0u);
  EXPECT_EQ(damage.GetBreakCount(), 0);
}

TEST(Cage, CA04_SameRuleForProjectileAndCube)
{
  SceneObjects scene;
  const EntityId first_cage = scene.createEntity<CageBlock>();
  const EntityId second_cage = scene.createEntity<CageBlock>();
  DamageSystem damage(&scene);
  damage.AddCage(first_cage, CageBlock::kBreakThreshold);
  damage.AddCage(second_cage, CageBlock::kBreakThreshold);

  damage.OnCollision(MakeEnter(kProjectileId, first_cage, 4.0f));
  damage.OnCollision(MakeEnter(kCubeId, second_cage, 4.0f));

  EXPECT_EQ(scene.pendingRemovals(), 2u);
  EXPECT_EQ(damage.GetBreakCount(), 2);
}

TEST(Cage, CA05_DestructionIsDeferred)
{
  SceneObjects scene;
  physics::PhysicsWorld world;
  cyclone::CollisionPlane ground;
  AddGround(world, ground);
  const EntityId cage = scene.createEntity<CageBlock>();
  const EntityId shot = scene.createEntity<StandardProjectile>();
  static_cast<Projectile*>(scene.get(shot))->fire(
      cyclone::Vector3(2.6f, 0.65f, 0.0f), cyclone::Vector3(6.0f, 0.0f, 0.0f));
  scene.registerAll(world);
  DamageSystem damage(&scene);
  damage.AddCage(cage, CageBlock::kBreakThreshold);
  world.Subscribe(damage);

  for (int step = 0; step < 120 && damage.GetBreakCount() == 0; ++step)
  {
    world.Step(kStep);
  }
  ASSERT_EQ(damage.GetBreakCount(), 1);
  EXPECT_NE(scene.get(cage), nullptr);  // encore vivante pendant le pas
  EXPECT_EQ(scene.pendingRemovals(), 1u);

  scene.flushRemovals(world);
  EXPECT_EQ(scene.get(cage), nullptr);
  EXPECT_EQ(world.GetRegistrationCount(), 1);
  world.Step(kStep);                    // plus aucun pointeur vers la cage
  EXPECT_EQ(world.GetRegistrationCount(), 1);
}

TEST(Cage, CA06_HasOneColliderAndRemainsQuietAtRest)
{
  SceneObjects scene;
  physics::PhysicsWorld world;
  cyclone::CollisionPlane ground;
  AddGround(world, ground);
  const EntityId cage = scene.createEntity<CageBlock>();
  scene.registerAll(world);
  EventCounter counter;
  world.Subscribe(counter);
  int contacts = 0;

  for (int step = 0; step < 600; ++step)
  {
    world.Step(kStep);
    contacts += world.GetContactCount();
  }
  const cyclone::Vector3 position = scene.get(cage)->body().getPosition();
  EXPECT_EQ(world.GetRegistrationCount(), 1);
  EXPECT_EQ(contacts, 0);
  EXPECT_EQ(counter.count, 0);
  EXPECT_NEAR(position.x, 3.6f, 1e-6f);
  EXPECT_NEAR(position.y, 0.65f, 1e-6f);
  EXPECT_NEAR(position.z, 0.0f, 1e-6f);
}

// Bonus (enonce M8, point 4) : tir direct du lanceur, azimut 0, elevation
// 9 degres, 16 m/s, sans pilier ni cube : la cage casse.
TEST(Cage, DirectShotFromLauncherBreaksCage)
{
  SceneObjects scene;
  physics::PhysicsWorld world;
  cyclone::CollisionPlane ground;
  AddGround(world, ground);
  const EntityId cage = scene.createEntity<CageBlock>();
  const EntityId shot = scene.createEntity<StandardProjectile>();
  Launcher launcher;
  launcher.SetAim(0.0f, 9.0f);
  launcher.SetSpeed(16.0f);
  const ShotSettings settings = launcher.GetShotSettings();
  static_cast<Projectile*>(scene.get(shot))->fire(
      settings.origin, settings.direction * settings.speed);
  scene.registerAll(world);
  DamageSystem damage(&scene);
  damage.AddCage(cage, CageBlock::kBreakThreshold);
  world.Subscribe(damage);

  int step = 0;
  while (step < 120 && damage.GetBreakCount() == 0)
  {
    world.Step(kStep);
    scene.flushRemovals(world);
    ++step;
  }
  EXPECT_EQ(damage.GetBreakCount(), 1);
  EXPECT_EQ(scene.get(cage), nullptr);
  EXPECT_GE(step, 35);  // reference du prof : environ le pas 41
  EXPECT_LE(step, 50);
}

TEST(Audio, AU02_CageBreakSoundIsUnique)
{
  SceneObjects scene;
  const EntityId cage = scene.createEntity<CageBlock>();
  SoundCounter sounds;
  DamageSystem damage(&scene);
  damage.SetAudio(&sounds);
  damage.AddCage(cage, CageBlock::kBreakThreshold);

  damage.OnCollision(MakeEnter(kProjectileId, cage, 4.0f));
  damage.OnCollision(MakeEnter(kProjectileId, cage, 5.0f));

  EXPECT_EQ(sounds.breaks, 1);
  EXPECT_EQ(scene.pendingRemovals(), 1u);
}

// Bonus : au plus un son d'impact par pas, et rien pour un choc trop doux.
TEST(Audio, ImpactSoundOncePerStep)
{
  SoundCounter sounds;
  AudioFeedback feedback;
  feedback.SetAudio(&sounds);
  physics::CollisionEvent soft = MakeEnter(kProjectileId, kCubeId, 0.5f);
  physics::CollisionEvent hard = MakeEnter(kProjectileId, kCubeId, 4.0f);
  soft.step_index = 1;
  hard.step_index = 1;

  feedback.OnCollision(soft);
  EXPECT_EQ(sounds.impacts, 0);
  feedback.OnCollision(hard);
  feedback.OnCollision(hard);
  EXPECT_EQ(sounds.impacts, 1);
  hard.step_index = 2;
  feedback.OnCollision(hard);
  EXPECT_EQ(sounds.impacts, 2);
}
