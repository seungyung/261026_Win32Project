#pragma once
#include <algorithm>
#include <cmath>

struct Status
{
    float hp = 20.f;
    int damageMultiplier = 1;

    float GetAtk() const { return m_baseAtk * m_atkMultiplier; }
    float GetDef() const { return m_baseDef * m_defMultiplier; }
    int GetMaxHp() const
    {
        return std::max(1, static_cast<int>(std::round(m_baseMaxHp * m_maxHpMultiplier)));
    }

    void AddBaseStats(float atk, float def, int maxHp)
    {
        m_baseAtk += atk;
        m_baseDef += def;
        m_baseMaxHp += maxHp;
        ClampHp();
    }

    void ScaleAtk(float factor) { m_atkMultiplier *= factor; }
    void ScaleDef(float factor) { m_defMultiplier *= factor; }
    void ScaleMaxHp(double factor)
    {
        m_maxHpMultiplier *= factor;
        ClampHp();
    }

private:
    void ClampHp()
    {
        hp = std::min(hp, static_cast<float>(GetMaxHp()));
    }

    float m_baseAtk = 10.f;
    float m_baseDef = 1.f;
    int m_baseMaxHp = 20;
    float m_atkMultiplier = 1.f;
    float m_defMultiplier = 1.f;
    double m_maxHpMultiplier = 1.0;
};
