#include "GameOverState.h"

void FSM::GameOverState::OnEnter()
{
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