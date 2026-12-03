#include "GameOverState.h"
#include "GameController.h"

void FSM::GameOverState::OnEnter(GameController& _context)
{
}

void FSM::GameOverState::Update(GameController& _context)
{
	_context.HandleRestart();
}

void FSM::GameOverState::OnExit(GameController& _context)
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