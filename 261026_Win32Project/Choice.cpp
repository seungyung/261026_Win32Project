#include "pch.h"
#include "Choice.h"
#include "BattleSettings.h"
#include "ResourceManager.h"

void Choice::Confirm()
{
	if (m_onConfirm != nullptr)
		m_onConfirm();
}