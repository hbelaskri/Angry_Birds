#ifndef SIEGELAB_LIBRARY_AUDIO_FEEDBACK_H_
#define SIEGELAB_LIBRARY_AUDIO_FEEDBACK_H_

#include <cstdint>

#include "dependencies.h"
#include "IAudioCommands.h"
#include "i_collision_listener.h"

// Joue le son d'impact sur les vrais chocs (evenements Enter assez forts).
// Au plus un son d'impact par pas physique, pour eviter les repetitions
// quand plusieurs objets se touchent en meme temps.
class AudioFeedback : public physics::ICollisionListener
{
 public:
  static constexpr cyclone::real kImpactSoundSpeed = 1.5f;  // m/s

  void SetAudio(IAudioCommands* _audio);
  void Reset();
  void OnCollision(const physics::CollisionEvent& _event) override;

 private:
  IAudioCommands* m_audio = nullptr;
  bool            m_has_played = false;
  std::uint64_t   m_last_step = 0;
};

#endif  // SIEGELAB_LIBRARY_AUDIO_FEEDBACK_H_
