#pragma once
#include <array>
#include <memory>

#include "Scene.h"
#include "BattlePahse.h"
#include "BattleSettings.h"
#include "Choice.h"

using std::array;

class MainBoxUI;
class HealthBarUI;
class Player;
class Enemy;
class ActionCommand;
class ButtonUI;
class Inventory;
class BulletAttack;

class BattleScene : public Scene
{
public:
	// Scene을(를) 통해 상속됨
	void Init() override;
protected:
	void OnUpdate() override;
private:
	bool ConfirmDown() const { return GET_KEYDOWN(Key::ENTER) || GET_KEYDOWN(Key::SPACE);}
	bool CancelDown() const { return GET_KEYDOWN(Key::ESC) || GET_KEYDOWN(Key::X); }
	void ApplyPlayerAttack();
	void ExitPhase(BattlePhase prev);
	void ChangePhase(BattlePhase next);

	void AllButtonSetActive(bool active);
	void DeselectButton();
	void SelectButton(int idx);

	void GenerateObject();
	void GeneratePlayer();
	Enemy* GenerateEnemy();
	void GenerateUI();
	void GenerateButtonUI();
	void SetupUI();

	array<Choice, Layout::CHOICE_COUNT> BuildBattleChoice();
	array<Choice, Layout::CHOICE_COUNT> BuildBagChoice();
private:
	//Player
	Player* m_player;
	int m_lastDamage;
	int m_hitsAtPatternStart = 0;
	bool m_lastPatternNoHit = false;

	//UI
	MainBoxUI* m_mainBox;
	HealthBarUI* m_playerHpBar;
	HealthBarUI* m_enemyHpBar;
	ActionCommand* m_actionCommand;
	ButtonUI* m_buttons[Layout::BUTTON_COUNT];
	int m_btnSelectedIdx;
	
	//Enemy
	Enemy* m_enemy;
	BulletAttack* m_attack = nullptr;
	
	//Scene
	BattlePhase m_phase = BattlePhase::ActionMenu;
	float m_phaseTime;
};