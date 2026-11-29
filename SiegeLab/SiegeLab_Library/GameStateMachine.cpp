#include "GameStateMachine.h"
#include "IGameState.h"

void FSM::GameStateMachine::ChangeState(IGameState* _state)
{
    if (_state == nullptr || _state == m_current_state ||
        m_is_transitioning)
    {
        return;
    }

    m_is_transitioning = true;

    if (m_current_state != nullptr)
    {
        m_current_state->OnExit();
    }

    m_current_state = _state;
    m_current_state->OnEnter();

    m_is_transitioning = false;
}

FSM::IGameState* FSM::GameStateMachine::GetCurrentState() const
{
	return m_current_state;
}
