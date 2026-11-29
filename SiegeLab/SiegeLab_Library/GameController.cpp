#include "GameController.h"
#include "IGameState.h"
#include "pch.h"

void FSM::GameController::Start()
{
	m_state_machine.ChangeState(&m_start_state);
}

void FSM::GameController::HandleEnter()
{
	if (m_state_machine.GetCurrentState() == &m_start_state)
	{
		m_state_machine.ChangeState(&m_playing_state);
	}
}
FSM::IGameState* FSM::GameController::GetCurrentState() const 
{
	return m_state_machine.GetCurrentState();
}

void FSM::GameController::OnCageDestroyed()
{
	if (m_state_machine.GetCurrentState() != &m_playing_state)
	{
		return;
	}

	m_remaining_cages = 0;
	m_score += 100;

	m_game_over_state.SetResult(GameResult::kWin);
	m_state_machine.ChangeState(&m_game_over_state);
}

int FSM::GameController::GetRemainingCages() const
{
	return m_remaining_cages;
}

int FSM::GameController::GetScore() const
{
	return m_score;
}

int FSM::GameController::GetRemainingRounds() const
{
	return m_remaining_rounds;
}

void FSM::GameController::UpdateSettling(
	double _dt, bool _projectile_active, bool _bodies_settled)
{
	if (m_state_machine.GetCurrentState() != &m_playing_state ||
		m_remaining_rounds > 0 || _projectile_active)
	{
		m_rest_time = 0.0;
		m_settling_time = 0.0;
		return;
	}

	m_settling_time += _dt;
	m_rest_time = _bodies_settled ? m_rest_time + _dt : 0.0;

	if (m_rest_time >= kMinRestTime ||
		m_settling_time >= kMaxSettlingTime - 1e-9)
	{
		m_game_over_state.SetResult(GameResult::kLose);
		m_state_machine.ChangeState(&m_game_over_state);
	}
}

bool FSM::GameController::CanFire() const
{
	return m_state_machine.GetCurrentState() == &m_playing_state
		&& m_remaining_rounds > 0;
}

void FSM::GameController::OnShotFired()
{
	if (!CanFire())
	{
		return;
	}

	--m_remaining_rounds;

	if (m_sounds != nullptr)
	{
		m_sounds->PlayShot();
	}
}
void FSM::GameController::HandleRestart()
{
	m_remaining_rounds = 3;
	m_remaining_cages = 1;
	m_score = 0;

	m_rest_time = 0.0;
	m_settling_time = 0.0;

	m_state_machine.ChangeState(&m_start_state);
}

void FSM::GameController::SetSoundBank(IAudioCommands* _sounds)
{
	m_sounds = _sounds;
	m_game_over_state.SetSoundBank(_sounds);
}