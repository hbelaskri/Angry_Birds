#include "GameOverState.h"

void FSM::GameOverState::OnEnter()
{
	if (m_sounds == nullptr)
	{
		return;
	}

	if (m_result == GameResult::kWin)
	{
		m_sounds->PlayWin();
	}
	else
	{
		m_sounds->PlayLose();
	}
}
void FSM::GameOverState::OnExit()
{
}

void FSM::GameOverState::SetResult(GameResult _result)
{
	m_result = _result;
}

FSM::GameResult FSM::GameOverState::GetResult() const
{
	return m_result;
}

void FSM::GameOverState::SetSoundBank(IAudioCommands* _sounds)
{
	m_sounds = _sounds;
}