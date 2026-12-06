#ifndef SIEGELAB_LIBRARY_DAMAGE_SYSTEM_H_
#define SIEGELAB_LIBRARY_DAMAGE_SYSTEM_H_

#include <vector>

#include "dependencies.h"
#include "EntityId.h"
#include "IAudioCommands.h"
#include "SceneObjects.h"
#include "i_collision_listener.h"

// Ecoute les evenements de collision. Un Enter qui touche une cage avec
// une vitesse d'impact >= son seuil la casse : une seule fois, et sans
// regarder ce qui l'a touchee (projectile ou cube, meme regle).
// Le son de casse est joue une seule fois, au moment de la casse.
// La suppression est differee : on la demande a SceneObjects, qui la fera
// apres la resolution des contacts (flushRemovals).
class DamageSystem : public physics::ICollisionListener
{
 public:
  explicit DamageSystem(SceneObjects* _scene);

  void AddCage(EntityId _id, cyclone::real _break_speed);
  void SetAudio(IAudioCommands* _audio);
  void Clear();
  void OnCollision(const physics::CollisionEvent& _event) override;
  int  GetBreakCount() const;

 private:
  struct CageTarget
  {
    EntityId      id;
    cyclone::real break_speed = 0.0f;
    bool          broken = false;
  };

  bool Involves(const physics::CollisionEvent& _event, EntityId _id) const;

  SceneObjects*           m_scene = nullptr;
  IAudioCommands*         m_audio = nullptr;
  std::vector<CageTarget> m_cages;
  int                     m_break_count = 0;
};

#endif  // SIEGELAB_LIBRARY_DAMAGE_SYSTEM_H_
