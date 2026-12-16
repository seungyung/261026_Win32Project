#pragma once

struct CharacterStats
{
    int hp = 20;
    int maxHp = 20;
    int atk = 10;
    float def = 1.f;

    void ChangeMaxHp(int amount, int percent = 0)
    {
        const int previous = maxHp;
        m_baseMaxHp += amount;
        m_hpPercent += percent;
        maxHp = std::max(1, (m_baseMaxHp * m_hpPercent + 50) / 100);
        if (hp > 0)
            hp = std::clamp(hp + maxHp - previous, 1, maxHp);
    }

private:
    int m_baseMaxHp = 20;
    int m_hpPercent = 100;
};