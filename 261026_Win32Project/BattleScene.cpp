#include "pch.h"
#include "BattleSettings.h"
#include "BattleScene.h"
#include "MainBox.h"
#include "HealthBar.h"
#include "TimingBar.h"
#include "Player.h"
#include "Enemy.h"
#include "SceneManager.h"
#include "TestEnemy.h"
#include "Button.h"

void BattleScene::Init()
{
	m_phaseTime = 0.f;

	m_mainBox = AddObject<MainBox>(Layer::UI);
	m_mainBox->SetTarget(Layout::MENU_BOX_POS, Layout::MENU_BOX_SIZE);
	m_mainBox->SnapToTarget();

	m_player = AddObject<Player>(Layer::Player);
	m_player->SetPos(Layout::DEFAULT_PLAYER_POS);
	m_player->SetSize(Layout::DEFAULT_PLAYER_SIZE);
	m_player->SetBox(m_mainBox);
	m_player->SetActive(false);

	m_healthBar = AddObject<HealthBar>(Layer::UI);
	m_healthBar->SetPlayer(m_player);
	m_healthBar->SetActive(true);

	m_enemy = AddObject<TestEnemy>(Layer::Enemy);
	m_enemy->SetActive(true);

	m_actionCommand = AddObject<TimingBar>(Layer::UI);
	m_actionCommand->SetPos(Layout::MENU_BOX_POS);
	m_actionCommand->SetActive(false);

	m_button1 = AddObject<Button>(Layer::UI);
	m_button1->SetPos(Layout::BUTTON1_POS);
	m_button1->SetSize(Layout::BUTTON_SIZE);
	m_button1->SetActive(false);

	m_button2 = AddObject<Button>(Layer::UI);
	m_button2->SetPos(Layout::BUTTON2_POS);
	m_button2->SetSize(Layout::BUTTON_SIZE);
	m_button2->SetActive(false);

	m_button3 = AddObject<Button>(Layer::UI);
	m_button3->SetPos(Layout::BUTTON3_POS);
	m_button3->SetSize(Layout::BUTTON_SIZE);
	m_button3->SetActive(false);

	m_button4 = AddObject<Button>(Layer::UI);
	m_button4->SetPos(Layout::BUTTON4_POS);
	m_button4->SetSize(Layout::BUTTON_SIZE);
	m_button4->SetActive(false);
	
	SelectedButton(0);
	ChangePhase(BattlePhase::Menu);
}

void BattleScene::OnUpdate()
{
	m_phaseTime += fDT;

	switch (m_phase)
	{
	case BattlePhase::Menu:
		if (GET_KEYDOWN(Key::A)) SelectedButton(m_btnSelectedIdx - 1);
		if (GET_KEYDOWN(Key::D)) SelectedButton(m_btnSelectedIdx + 1);

		if (ConfirmDown())
		{
			if (m_btnSelectedIdx == 0)
				ChangePhase(BattlePhase::Attack);
		}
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
	case BattlePhase::GameOver:
		if (GET_KEYDOWN(Key::ENTER))
			GET_SINGLE(SceneManager)->LoadScene(L"Title");
		break;
	}
}

void BattleScene::OnRender(HDC hdc){}

void BattleScene::OnRelease()
{
}

void BattleScene::ApplyPlayerAttack()
{
	float accuracy = m_actionCommand->GetMultiplier();
	if (accuracy < 0.f)
	{
		m_lastDamage = -1;
		return;
	}
	int raw = (m_player->GetAtk() - m_enemy->GetDef() * accuracy);
	m_lastDamage = std::max(1, (int)std::round(raw));
	//대미지 판정ㄴ
	//m_enemy->TakeDamage(m_lastDamage);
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
		m_button1->SetActive(true);
		m_button2->SetActive(true);
		m_button3->SetActive(true);
		m_button4->SetActive(true);
		break;
	case BattlePhase::Attack:
		m_player->SetActive(false);
		m_button1->SetActive(false);
		m_button2->SetActive(false);
		m_button3->SetActive(false);
		m_button4->SetActive(false);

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

void BattleScene::SelectedButton(int idx)
{
	if (idx > 3) idx = 0;
	else if (idx < 0) idx = 3;
	m_btnSelectedIdx = idx;

	if (idx == 0)
	{
		m_button1->SetSelected(true);
		m_button2->SetSelected(false);
		m_button3->SetSelected(false);
		m_button4->SetSelected(false);
	}
	else if (idx == 1)
	{
		m_button1->SetSelected(false);
		m_button2->SetSelected(true);
		m_button3->SetSelected(false);
		m_button4->SetSelected(false);
	}
	else if (idx == 2)
	{
		m_button1->SetSelected(false);
		m_button2->SetSelected(false);
		m_button3->SetSelected(true);
		m_button4->SetSelected(false);
	}
	else if (idx == 3)
	{
		m_button1->SetSelected(false);
		m_button2->SetSelected(false);
		m_button3->SetSelected(false);
		m_button4->SetSelected(true);
	}
}
