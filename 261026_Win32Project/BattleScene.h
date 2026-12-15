#pragma once
#include "Scene.h"
#include "BattlePahse.h"

class MainBox;
class HealthBar;
class Player;
class Enemy;
class ActionCommand;
class Button;

class BattleScene : public Scene
{
public:
	// Scene을(를) 통해 상속됨
	void Init() override;
public:
	MainBox* GetBox() const { return m_mainBox; }
	Player* GetPlayer() const { return m_player; }
	bool ConfirmDown() const { return GET_KEYDOWN(Key::ENTER);}
protected:
	void OnUpdate() override;
	void OnRender(HDC hdc) override;
	void OnRelease() override;
private:
	void ApplyPlayerAttack();
	void ChangePhase(BattlePhase next);
	void SelectedButton(int idx);
private:
	MainBox* m_mainBox;
	HealthBar* m_healthBar;
	Player* m_player;
	Enemy* m_enemy;
	ActionCommand* m_actionCommand;

	Button* m_button1;
	Button* m_button2;
	Button* m_button3;
	Button* m_button4;
	int m_btnSelectedIdx;
	
	BattlePhase m_phase = BattlePhase::Menu;
	int m_lastDamage;
	float m_phaseTime;
};



