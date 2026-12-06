#include "pch.h"
#include "StartState.h"
#include "GameController.h"

void FSM::StartState::OnEnter(GameController& _context)
{
	_context.RebuildScene();
}

void FSM::StartState::Update(GameController&)
{
}

void FSM::StartState::OnExit(GameController&)
{
}