#pragma once

struct CharacterStats;

struct ArtifactContext {
    int currentHp = 0;
    int maxHp = 0;
    int enemyCount = 0;
    bool isBossRoom = false;
};

class Artifact {
public:
    Artifact(int id, const wstring& name, const wstring& description)
        : m_id(id),
        m_name(name),
        m_description(description)
    {
    }

    virtual ~Artifact() = default;

    virtual void Apply(CharacterStats& stats) = 0;
    virtual void Remove(CharacterStats& stats) = 0;

    virtual void UpdateCondition(CharacterStats& stats, const ArtifactContext& context)
    {
    }

    int GetId() const 
    {
        return m_id;
    }

    const wstring& GetName() const 
    {
        return m_name;
    }

    const wstring& GetDescription() const
    {
        return m_description;
    }

protected:
    int m_id = 0;
    wstring m_name;
    wstring m_description;
};
