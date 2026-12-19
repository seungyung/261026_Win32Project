#include "BattleSettings.h"
#include "BattleScene.h"
#include "MainBoxUI.h"
#include "HealthBarUI.h"
#include "TimingBar.h"
#include "Player.h"
#include "Enemy.h"
#include "SceneManager.h"
#include "ButtonUI.h"
#include "Choice.h"
#include "Inventory.h"
#include "IEatable.h"
#include "MapManager.h"
#include "SoundManager.h"
#include "EnemyType.h"
#include "Food.h"
#include "InventoryManager.h"
#include "CollisionManager.h"
#include "BulletAttack.h"
#include "LanceEnemy.h"
#include "KSY/Enemy/MirrorEnemy/MirrorEnemy.h"
#include "KSY/Enemy/ClockKeeper/ClockEnemy.h"

using std::clamp;
using std::make_unique;
using std::format;
using std::max;
using std::round;

void BattleScene::Init()
{
	const StageType stageType = GET_SINGLE(MapManager)->GetCurrentStage().type;
	const bool isBoss = stageType == StageType::MiniBoss || stageType == StageType::Boss;
	GET_SINGLE(SoundManager)->PlayBGM(isBoss
	    ? L"Sound\\BGM\\BGM_Boss.ogg"
	    : L"Sound\\BGM\\BGM_Battle.ogg");

	m_phaseTime = 0.f;
	m_phase = BattlePhase::ActionMenu;
	GET_SINGLE(SoundManager)->Play("Stage_BattleStart", 0.6f);
	m_lastPatternNoHit = false;
	m_attack = nullptr;
	GET_SINGLE(CollisionManager)->SetLayerCollision(Layer::Player, Layer::Bullet, true);

	//나중에 연결하면 GenerateEnemy() 메서드로 교체ㄱㄱ .
	//m_enemy = GenerateEnemy();
	//m_enemy = AddObject<MirrorEnemy>(Layer::Enemy);
	//m_enemy = AddObject<ClockEnemy>(Layer::Enemy);
	m_enemy = AddObject<LanceEnemy>(Layer::Enemy);

	//Init
	GenerateObject();
	SetupUI();

	//보여주기용 코드
	Inventory& inventory = GET_SINGLE(InventoryManager)->GetInventory();
	inventory.AddElement(make_unique<CinnamonPie>(), 0);
	inventory.AddElement(make_unique<CinnamonPie>(), 1);
	inventory.AddElement(make_unique<CreamPie>(), 2);
	inventory.AddElement(make_unique<CreamPie>(), 3);
	inventory.AddElement(make_unique<CherryPie>(), 4);
	inventory.AddElement(make_unique<CherryPie>(), 5);

	ChangePhase(BattlePhase::ActionMenu);
}

void BattleScene::SetupUI()
{
	m_player->SetBox(m_mainBox);
	m_player->SetActive(false);
	
	m_playerHpBar->SetPos(Layout::HPBAR_POS);
	m_playerHpBar->SetSize(Layout::HPBAR_SIZE);
	m_playerHpBar->SetShowText(true);

	m_enemyHpBar->SetPos(Layout::ENEMY_HPBAR_POS);
	m_enemyHpBar->SetSize(Layout::ENEMY_HPBAR_SIZE);
	m_enemyHpBar->SetShowText(false);

	m_playerHpBar->SetActive(true);
	m_enemyHpBar->SetActive(false);
	m_actionCommand->SetActive(false);
	SelectButton((int)Layout::ButtonType::ACTION);
}

void BattleScene::OnUpdate()
{
	m_phaseTime += fDT;

	switch (m_phase)
	{
	case BattlePhase::ActionMenu:
		if (GET_KEYDOWN(Key::A)) SelectButton(m_btnSelectedIdx - 1);
		if (GET_KEYDOWN(Key::D)) SelectButton(m_btnSelectedIdx + 1);
		if (ConfirmDown())
			ChangePhase(BattlePhase::ChoiceMenu);
		break;
	case BattlePhase::ChoiceMenu:
		if (GET_KEYDOWN(Key::A)) m_mainBox->MoveChoice({ -1, 0 });
		if (GET_KEYDOWN(Key::D)) m_mainBox->MoveChoice({ 1, 0 });
		if (GET_KEYDOWN(Key::S)) m_mainBox->MoveChoice({ 0, 1 });
		if (GET_KEYDOWN(Key::W)) m_mainBox->MoveChoice({ 0, -1 });
		if (ConfirmDown())
			m_mainBox->ConfirmChoice();
		else if (CancelDown())
			ChangePhase(BattlePhase::ActionMenu);
		break;
	case BattlePhase::Attack:
		if (m_actionCommand->IsDone())
		{
			ApplyPlayerAttack();
			ChangePhase(BattlePhase::AttackResult);
		}
		break;
	case BattlePhase::ItemResult:
	case BattlePhase::AttackResult:
		if (m_phaseTime >= Layout::ATTACKRESULT_VIEWTIME)
			ChangePhase(m_enemy->IsDead() ? BattlePhase::Win : BattlePhase::BoxResize);
		break;
	case BattlePhase::BoxResize:
		if (m_mainBox->IsSnapped())
			ChangePhase(BattlePhase::Defend);
		break;
	case BattlePhase::Defend:
		if (m_attack != nullptr)
			m_attack->Update();
		if (m_player->IsDead())
			ChangePhase(BattlePhase::GameOver);
		else if (m_attack ? m_attack->IsFinished() : m_phaseTime >= Rule::DEFAULT_DEFEND_TIME)
			ChangePhase(BattlePhase::ActionMenu);
		break;
	case BattlePhase::Win:
		if (GET_KEYDOWN(Key::ENTER))
			GET_SINGLE(MapManager)->CompleteStage();
		break;
	case BattlePhase::GameOver:
		if (GET_KEYDOWN(Key::ENTER))
			GET_SINGLE(SceneManager)->LoadScene(L"Title");
		break;
	}
}

void BattleScene::ApplyPlayerAttack()
{
	float accuracy = m_actionCommand->GetMultiplier();
	if (accuracy < 0.f)
	{
		m_lastDamage = -1;
		GET_SINGLE(SoundManager)->Play("Battle_AttackMiss");
		return;
	}
	ArtifactContext context;
	context.currentHp = m_player->GetHp();
	context.maxHp = m_player->GetMaxHp();
	context.enemyHp = m_enemy->GetHp();
	context.enemyMaxHp = m_enemy->GetMaxHp();
	context.lastPatternNoHit = m_lastPatternNoHit;

	const Status stats = GET_SINGLE(MapManager)->GetAttackStats(context);
	float raw = stats.GetAtk() - m_enemy->GetDef() * accuracy;
	m_lastDamage = max(1, (int)round(raw)) * stats.damageMultiplier;
	//대미지 판정ㄴ
	m_enemy->TakeDamage(m_lastDamage);
	if (m_enemy->IsDead())
		GET_SINGLE(SoundManager)->Play("Enemy_Death");
}

void BattleScene::ExitPhase(BattlePhase prev)
{
	switch (prev)
	{
	case BattlePhase::ChoiceMenu:
		m_mainBox->ClearSelection();
		m_player->SetActive(false);
		m_actionCommand->SetActive(false);
		break;
	case BattlePhase::AttackResult:
		m_actionCommand->SetActive(false);
		m_enemyHpBar->SetActive(false);
		break;
	case BattlePhase::Defend:
		m_lastPatternNoHit = m_attack && m_player->GetHitCount() == m_hitsAtPatternStart;
		if (m_attack != nullptr)
			m_attack->End();
		m_attack = nullptr;
		m_player->SetActive(false);
		break;
	case BattlePhase::Win:
	case BattlePhase::GameOver:
		break;
	}
}

void BattleScene::ChangePhase(BattlePhase next)
{
	m_phaseTime = 0.f;
	ExitPhase(m_phase);
	if (m_phase == BattlePhase::Defend && next == BattlePhase::ActionMenu)
		GET_SINGLE(SoundManager)->Play("Battle_DefendEnd");
	m_phase = next;

	switch (next)
	{
	case BattlePhase::ActionMenu:
		m_mainBox->SetTarget(Layout::MENU_BOX_POS, Layout::MENU_BOX_SIZE);
		m_mainBox->SetActive(true);
		AllButtonSetActive(true);
		SelectButton(m_btnSelectedIdx);
		break;
	case BattlePhase::ChoiceMenu:
		DeselectButton();
		GET_SINGLE(SoundManager)->Play("UI_Confirm");
		m_mainBox->SelectFirstChoice();
		break;
	case BattlePhase::Attack:
		AllButtonSetActive(false);
		m_mainBox->RemoveTextAll();

		m_actionCommand->SetActive(true);
		m_actionCommand->Start();
		GET_SINGLE(SoundManager)->Play("Battle_AttackStart");
		break;
	case BattlePhase::AttackResult:
		AllButtonSetActive(false);
		m_enemyHpBar->SetActive(m_lastDamage > 0);
		break;
	case BattlePhase::ItemResult:
		AllButtonSetActive(false);
		break;
	case BattlePhase::BoxResize:
		m_attack = m_enemy->NextAttack();
		if (m_attack)
			GET_SINGLE(SoundManager)->Play("Enemy_AttackReady");
		m_mainBox->SetTarget(Layout::DEFEND_BOX_POS, m_attack ? m_attack->GetBoxSize() : Layout::DEFEND_BOX_SIZE);
		break;
	case BattlePhase::Defend:
		m_hitsAtPatternStart = m_player->GetHitCount();
		GET_SINGLE(SoundManager)->Play("Battle_DefendStart");
		AllButtonSetActive(false);
		m_mainBox->RemoveTextAll();

		m_player->SetPos(m_attack ? m_attack->GetPlayerStartPos() : m_mainBox->GetPos());
		m_player->SetActive(true);
		if (m_attack)
			m_attack->Start({ this, m_mainBox, m_player, m_enemy });
		break;
	case BattlePhase::Win:
	{
		MapManager* map = GET_SINGLE(MapManager);
		map->SavePlayerHp(m_player->GetHp());
		GET_SINGLE(SoundManager)->Play("Stage_Victory");
		const Artifact* reward = map->ClaimReward();
		m_player->SetStats(map->GetPlayerStats());
		m_mainBox->SetChoiceResult(reward ? format(L"{} 획득!  [Enter]", reward->GetName()) : L"승리!  [Enter]");
		break;
	}
	case BattlePhase::GameOver:
		GET_SINGLE(SoundManager)->Play("Stage_GameOver", 0.65f);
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
}

void BattleScene::SelectButton(int idx)
{
	idx = clamp(idx, 0, Layout::BUTTON_COUNT - 1);
	if (idx != m_btnSelectedIdx)
		GET_SINGLE(SoundManager)->Play("UI_Move");

	m_buttons[m_btnSelectedIdx]->Deselect();
	m_btnSelectedIdx = idx;
	m_buttons[m_btnSelectedIdx]->Select();
}

void BattleScene::GenerateObject()
{
	GeneratePlayer();
	GenerateUI();
}

void BattleScene::GeneratePlayer()
{
	m_player = AddObject<Player>(Layer::Player);
	m_player->SetStats(GET_SINGLE(MapManager)->GetPlayerStats());
	m_player->SetPos(Layout::DEFAULT_PLAYER_POS);
	m_player->SetSize(Layout::DEFAULT_PLAYER_SIZE);
	
	m_actionCommand = AddObject<TimingBar>(Layer::UI);
	m_actionCommand->SetPos(Layout::MENU_BOX_POS);
}

Enemy* BattleScene::GenerateEnemy()
{
	const StageNode& stageNode = GET_SINGLE(MapManager)->GetCurrentStage();
	int id = stageNode.contentId;

	switch ((EnemyType)id)
	{
	case EnemyType::LanceEnemy: return AddObject<LanceEnemy>(Layer::Enemy);
	case EnemyType::MirrorEnemy: return AddObject<MirrorEnemy>(Layer::Enemy);
	case EnemyType::ClockEnemy: return AddObject<ClockEnemy>(Layer::Enemy);
	default: return nullptr;
	}
}

void BattleScene::GenerateUI()
{
	m_mainBox = AddObject<MainBoxUI>(Layer::UI);
	m_playerHpBar = AddObject<HealthBarUI>(Layer::UI, m_player, PenType::Yellow1, BrushType::Yellow);
	m_enemyHpBar = AddObject<HealthBarUI>(Layer::UI, m_enemy, PenType::Green, BrushType::Green);
	GenerateButtonUI();
}

void BattleScene::GenerateButtonUI()
{
	ButtonUI* button = nullptr;
	for (int i = 0; i < Layout::BUTTON_COUNT; ++i)
	{
		m_buttons[i] = AddObject<ButtonUI>(Layer::UI);
		button = m_buttons[i];
		float x = Layout::BUTTON_AREA_LEFT + Layout::BUTTON_AREA_WIDTH * (i + 0.5f) / Layout::BUTTON_COUNT;
		button->SetPos({ x, Layout::BUTTON_ROW_Y });
		button->SetSize(Layout::BUTTON_SIZE);
		button->SetName(Layout::BUTTON_TEXTS[i]);
		button->SetActive(false);
	}

	ButtonUI* attackButton = m_buttons[(int)Layout::ButtonType::ACTION];
	ButtonUI* bagButton = m_buttons[(int)Layout::ButtonType::BAG];
	attackButton->RegisterOnSelected([this]() { m_mainBox->SetChoices(BuildBattleChoice()); });
	bagButton->RegisterOnSelected([this]() { m_mainBox->SetChoices(BuildBagChoice()); });
}

array<Choice, Layout::CHOICE_COUNT> BattleScene::BuildBattleChoice()
{
	return { { Choice(m_enemy->GetName().data(), [this]() {ChangePhase(BattlePhase::Attack);})}};
}

array<Choice, Layout::CHOICE_COUNT> BattleScene::BuildBagChoice()
{
	Inventory& inventory = GET_SINGLE(InventoryManager)->GetInventory();
	const auto& elements = inventory.GetElements();

	if (elements.empty()) return {};

	array<Choice, Layout::CHOICE_COUNT> result;
	for (int i = 0; i < Layout::CHOICE_COUNT; ++i)
	{
		if (elements[i] == nullptr) continue;
		IEatable& eatable = *elements[i];
		auto onConfirm = [this, &eatable, &inventory, i]()
			{
				float previousHp = m_player->GetHp();
				eatable.Eat(*m_player);
				if (m_player->GetHp() > previousHp)
					GET_SINGLE(SoundManager)->Play("Player_Heal");
				m_mainBox->SetChoices({});
				m_mainBox->SetChoiceResult(format(L"HP가 {} 회복되었다!", eatable.GetHealAmount()));
				inventory.RemoveElement(i);
				ChangePhase(BattlePhase::ItemResult);
			};
		result[i] = Choice(eatable.GetName(), onConfirm, eatable.GetTooltip());
	}
	return result;
}
