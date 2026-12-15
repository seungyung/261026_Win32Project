#include "pch.h"
#include "BattleSettings.h"
#include "BattleScene.h"
#include "MainBox.h"
#include "HealthBar.h"
#include "TimingBar.h"
#include "Player.h"
#include "Enemy.h"
#include "SceneManager.h"
#include "MapManager.h"
#include "TestEnemy.h"

void BattleScene::Init()
{
	m_phaseTime = 0.f;

	m_mainBox = AddObject<MainBox>(Layer::UI);
	m_mainBox->SetTarget(Layout::MENU_BOX_POS, Layout::MENU_BOX_SIZE);
	m_mainBox->SnapToTarget();

	m_player = AddObject<Player>(Layer::Player);
	m_player->SetStats(GET_SINGLE(MapManager)->GetPlayerStats());
	m_player->SetBox(m_mainBox);
	m_player->SetActive(false);

	m_healthBar = AddObject<HealthBar>(Layer::UI);
	m_healthBar->SetPlayer(m_player);
	m_healthBar->SetActive(true);

	m_enemy = AddObject<TestEnemy>(Layer::Enemy);
	m_enemy->SetActive(true);

	m_actionCommand = AddObject<TimingBar>(Layer::Effect);
	m_actionCommand->SetPos(Layout::MENU_BOX_POS);
	m_actionCommand->SetActive(false);
	
	ChangePhase(BattlePhase::Menu);
}

void BattleScene::OnUpdate()
{
	m_phaseTime += fDT;

	switch (m_phase)
	{
	case BattlePhase::Menu:
		if (ConfirmDown())
			ChangePhase(BattlePhase::Attack);
		break;
	case BattlePhase::Attack:
		if (m_actionCommand->IsDone())
		{
			ApplyPlayerAttack();
			ChangePhase(BattlePhase::AttackResult);
		}
		break;
	case BattlePhase::AttackResult:
		if (m_phaseTime >= 1.f)
			ChangePhase(m_enemy->IsDead() ? BattlePhase::Win : BattlePhase::BoxResize);
		break;
	case BattlePhase::BoxResize:
		if (m_mainBox->IsArrived())
			ChangePhase(BattlePhase::Defend);
		break;
	case BattlePhase::Defend:
		if (m_player->IsDead())
			ChangePhase(BattlePhase::GameOver);
		else if (m_phaseTime >= Rule::DEFAULT_DEFEND_TIME)
			ChangePhase(BattlePhase::Menu);
		break;
	case BattlePhase::Win:
		if (ConfirmDown())
			GET_SINGLE(MapManager)->CompleteStage();
		break;
	case BattlePhase::GameOver:
		if (ConfirmDown())
			GET_SINGLE(SceneManager)->LoadScene(L"Title");
		break;
	}
}

void BattleScene::OnRender(HDC hdc)
{
	if (m_phase != BattlePhase::Win)
		return;

	Utils::DrawTextColorBox(hdc, Layout::MENU_BOX_POS, Layout::MENU_BOX_SIZE,
		L"Victory!   [Enter] Continue", Colors::White);
}

void BattleScene::OnRelease()
{
	GET_SINGLE(MapManager)->SavePlayerHp(m_player->GetHp());
}

void BattleScene::ApplyPlayerAttack()
{
	float accuracy = m_actionCommand->GetMultiplier();
	if (accuracy < 0.f)
	{
		m_lastDamage = -1;
		return;
	}
	float raw = (m_player->GetAtk() - m_enemy->GetDef()) * accuracy;
	m_lastDamage = std::max(1, (int)std::round(raw));
	m_enemy->TakeDamage(m_lastDamage);
}

void BattleScene::ChangePhase(BattlePhase next)
{
	m_phaseTime = 0.f;
	m_phase = next;

	switch (next)
	{
	case BattlePhase::Menu:
		m_player->SetActive(false);
		m_actionCommand->SetActive(false);
		
		m_mainBox->SetTarget(Layout::MENU_BOX_POS, Layout::MENU_BOX_SIZE);
		m_mainBox->SetActive(true);
		break;
	case BattlePhase::Attack:
		m_player->SetActive(false);

		m_actionCommand->SetActive(true);
		m_actionCommand->Start();
		break;
	case BattlePhase::Defend:
		m_actionCommand->SetActive(false);

		m_mainBox->SetTarget(Layout::DEFEND_BOX_POS, Layout::DEFEND_BOX_SIZE);
		m_player->SetPos(m_mainBox->GetPos());
		m_player->SetActive(true);
		break;
	case BattlePhase::Win:
	case BattlePhase::GameOver:
		m_actionCommand->SetActive(false);
		m_mainBox->SetTarget(Layout::MENU_BOX_POS, Layout::MENU_BOX_SIZE);
		break;
	}
}
