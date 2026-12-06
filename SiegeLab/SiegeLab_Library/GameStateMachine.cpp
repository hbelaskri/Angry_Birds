#include "GameStateMachine.h"

FSM::GameStateMachine::GameStateMachine(IGameState& _start,
    IGameState& _playing,
    IGameState& _game_over)
    : m_states{ &_start, &_playing, &_game_over }
{
}

void FSM::GameStateMachine::ChangeState(GameState _state,
    GameController& _context)
{
    if (_state == GameState::kCount ||
        _state == m_current_state || m_is_transitioning)
    {
        return;
    }

    m_is_transitioning = true;

    if (m_current_state != GameState::kCount)
    {
        m_states[static_cast<int>(m_current_state)]->OnExit(_context);
    }

    m_current_state = _state;
    m_states[static_cast<int>(m_current_state)]->OnEnter(_context);

    m_is_transitioning = false;
}

void FSM::GameStateMachine::Update(GameController& _context)
{
    if (m_current_state != GameState::kCount && !m_is_transitioning)
    {
        m_states[static_cast<int>(m_current_state)]->Update(_context);
    }
}

FSM::GameState FSM::GameStateMachine::GetCurrentState() const
{
    return m_current_state;
}