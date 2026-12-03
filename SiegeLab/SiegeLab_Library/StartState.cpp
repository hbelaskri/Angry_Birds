#include "pch.h"
#include "StartState.h"
#include "GameController.h"

void FSM::StartState::OnEnter(GameController& _context)
{
}

void FSM::StartState::Update(GameController& _context)
{
	_context.HandleEnter();
}

void FSM::StartState::OnExit(GameController& _context)
{
}