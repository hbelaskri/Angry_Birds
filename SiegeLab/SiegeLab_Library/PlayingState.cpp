#include "PlayingState.h"
#include "GameController.h"

void FSM::PlayingState::OnEnter(GameController& _context)
{
}

void FSM::PlayingState::Update(GameController& _context)
{
	_context.UpdatePlaying();
}

void FSM::PlayingState::OnExit(GameController& _context)
{
}