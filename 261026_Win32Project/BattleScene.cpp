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
#include "Choice.h"
#include "Bag.h"
#include "IEatable.h"

void BattleScene::Init()
{
	m_phaseTime = 0.f;

	SetEnemy(new TestEnemy());

	m_mainBox = AddObject<MainBox>(Layer::UI);

	m_player = AddObject<Player>(Layer::Player);
	m_player->SetPos(Layout::DEFAULT_PLAYER_POS);
	m_player->SetSize(Layout::DEFAULT_PLAYER_SIZE);
	m_player->SetBox(m_mainBox);
	m_player->SetActive(false);

	m_bag = new Bag();

	m_healthBar = AddObject<HealthBar>(Layer::UI);
	m_healthBar->SetPlayer(m_player);
	m_healthBar->SetActive(true);

	m_actionCommand = AddObject<TimingBar>(Layer::UI);
	m_actionCommand->SetPos(Layout::MENU_BOX_POS);
	m_actionCommand->SetActive(false);

	Vec2 btnSize = { Layout::BUTTON_SIZE.x, 0.f };
	for (int i = 0; i < Layout::BUTTON_COUNT; ++i)
	{
		m_buttons[i] = AddObject<Button>(Layer::UI);
		m_buttons[i]->SetPos(Layout::BUTTON1_POS + (Layout::BUTTON_OFFSET + btnSize) * i);
		m_buttons[i]->SetSize(Layout::BUTTON_SIZE);
		m_buttons[i]->SetActive(false);
		m_buttons[i]->SetName(Layout::BUTTON_TEXTS[i]);
	}

	Button* actionButton = m_buttons[(int)Layout::ButtonType::ACTION];
	Button* bagButton = m_buttons[(int)Layout::ButtonType::BAG];
	//actionButton->RegisterOnSelected([actionButton]() {;});
	//bagButton->RegisterOnSelected([bagButton]() {;});
	
	SelectButton(0);
	ChangePhase(BattlePhase::Menu);
}
void BattleScene::SetEnemy(Enemy* enemy)
{
	m_enemy = enemy;
}
void BattleScene::OnUpdate()
{
	m_phaseTime += fDT;

	switch (m_phase)
	{
	case BattlePhase::Menu:
		if (m_mainBox->m_isChoosing)
		{
			if (GET_KEYDOWN(Key::A)) m_mainBox->MoveChoice({-1, 0});
			if (GET_KEYDOWN(Key::D)) m_mainBox->MoveChoice({ 1, 0 });
			if (GET_KEYDOWN(Key::S)) m_mainBox->MoveChoice({ 0, -1 });
			if (GET_KEYDOWN(Key::W)) m_mainBox->MoveChoice({ 0, 1 });
			if (GET_KEYDOWN(Key::ESC))
			{
				SelectButton(m_btnSelectedIdx);
				m_mainBox->m_isChoosing = false;
			}
		}
		else
		{
			if (GET_KEYDOWN(Key::A)) SelectButton(m_btnSelectedIdx - 1);
			if (GET_KEYDOWN(Key::D)) SelectButton(m_btnSelectedIdx + 1);
			if (ConfirmDown())
			{
				DeselectButton();
				m_mainBox->m_isChoosing = true;
			}
		}

		//if (ConfirmDown())
		//{
		//	if (m_btnSelectedIdx == 0)
		//		ChangePhase(BattlePhase::Attack);
		//}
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
		if (m_mainBox->IsSnapped())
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

		AllButtonSetActive(true);
		break;
	case BattlePhase::Attack:
		m_player->SetActive(false);
		AllButtonSetActive(false);

		m_actionCommand->SetActive(true);
		m_actionCommand->Start();
		break;
	case BattlePhase::Defend:
		m_actionCommand->SetActive(false);
		AllButtonSetActive(false);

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
void BattleScene::AllButtonSetActive(bool active)
{
	for (int i = 0; i < Layout::BUTTON_COUNT; ++i)
		m_buttons[i]->SetActive(active);
}
void BattleScene::DeselectButton()
{
	m_buttons[m_btnSelectedIdx]->Deselect();
	m_btnSelectedIdx = -1;
}
void BattleScene::SelectButton(int idx)
{
	if (idx > Layout::BUTTON_COUNT - 1) idx = 0;
	else if (idx < 0) idx = Layout::BUTTON_COUNT - 1;

	m_buttons[m_btnSelectedIdx]->Deselect();
	m_btnSelectedIdx = idx;
	m_buttons[m_btnSelectedIdx]->Select();
}

array<Choice, Layout::CHOICE_COUNT> BattleScene::BuildBattleChoice()
{
	return { { Choice(m_enemy->GetName(), nullptr) } };   // 나머지 3칸은 빈 Choice
}
array<Choice, Layout::CHOICE_COUNT> BattleScene::BuildBagChoice()
{
	const auto& elements = m_bag->GetElements();

	if (elements.empty()) return {};

	array<Choice, Layout::CHOICE_COUNT> result;
	for (int i = 0; i < Layout::CHOICE_COUNT; ++i)
	{
		if (elements[i] == nullptr) continue;
		IEatable& eatable = *elements[i];
		auto onConfirm = [this, &eatable]() {eatable.Eat(*m_player);};
		result[i] = Choice(eatable.GetName(), onConfirm);
	}
	return result;
}
