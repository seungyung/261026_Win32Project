#pragma once
#include <array>
#include <memory>

#include "Scene.h"
#include "BattlePahse.h"
#include "BattleSettings.h"
#include "Choice.h"

using std::array;

class MainBox;
class HealthBar;
class Player;
class Enemy;
class ActionCommand;
class Button;
class Bag;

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

	void GeneratePlayer();
	Enemy* GenerateEnemy();
	void GenerateUI();
	void GenerateButtonUI();

	array<Choice, Layout::CHOICE_COUNT> BuildBattleChoice();
	array<Choice, Layout::CHOICE_COUNT> BuildBagChoice();
private:
	//Player
	Player* m_player;
	Bag* m_bag;
	int m_lastDamage;

	//UI
	MainBox* m_mainBox;
	HealthBar* m_healthBar;
	ActionCommand* m_actionCommand;
	Button* m_buttons[Layout::BUTTON_COUNT];
	int m_btnSelectedIdx;
	
	//Enemy
	Enemy* m_enemy;
	
	//Scene
	BattlePhase m_phase = BattlePhase::Menu;
	float m_phaseTime;
};