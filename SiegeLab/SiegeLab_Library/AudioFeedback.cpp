#include "dependencies.h"
#include "AudioFeedback.h"

void AudioFeedback::SetAudio(IAudioCommands* _audio)
{
  m_audio = _audio;
}

void AudioFeedback::Reset()
{
  m_has_played = false;
  m_last_step = 0;
}

void AudioFeedback::OnCollision(const physics::CollisionEvent& _event)
{
  if (m_audio == nullptr ||
      _event.type != physics::CollisionEventType::kEnter ||
      _event.impact_speed < kImpactSoundSpeed)
  {
    return;
  }
  if (m_has_played && _event.step_index == m_last_step)
  {
    return;  // deja un son d'impact pendant ce pas
  }
  m_audio->PlayImpact();
  m_has_played = true;
  m_last_step = _event.step_index;
}
