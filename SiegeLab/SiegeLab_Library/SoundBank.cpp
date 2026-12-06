#include "pch.h"
#include "SoundBank.h"

void SoundBank::Load()
{
	m_shot = LoadSound("assets/sounds/Projectile.mp3");
	m_impact = LoadSound("assets/sounds/impact.mp3");
	m_cage_break = LoadSound("assets/sounds/cage_break.mp3");
	m_win = LoadSound("assets/sounds/Victory game sound.mp3");
	m_lose = LoadSound("assets/sounds/Game over sound.mp3");
}

void SoundBank::Unload()
{
	UnloadSound(m_shot);
	UnloadSound(m_impact);
	UnloadSound(m_cage_break);
	UnloadSound(m_win);
	UnloadSound(m_lose);
}

void SoundBank::PlayShot()
{
	PlaySound(m_shot);
}

void SoundBank::PlayImpact()
{
	PlaySound(m_impact);
}

void SoundBank::PlayCageBreak()
{
	PlaySound(m_cage_break);
}

void SoundBank::PlayWin()
{
	PlaySound(m_win);
}

void SoundBank::PlayLose()
{
	PlaySound(m_lose);
}