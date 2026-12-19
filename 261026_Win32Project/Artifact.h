#pragma once

struct Status;

struct ArtifactContext {
    float currentHp = 0.f;
    float maxHp = 0.f;
    float enemyHp = 0.f;
    float enemyMaxHp = 0.f;
    bool lastPatternNoHit = false;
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

    virtual void Apply(Status& stats) = 0;
    virtual void Remove(Status& stats) = 0;

    virtual void OnAcquire(Status& stats) { Apply(stats); }
    virtual void UpdateCondition(Status& stats, const ArtifactContext& context)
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
    
    wstring GetIconKey() const
    {
        return std::format(L"Artifact_{}", m_id);
    }

protected:
    int m_id = 0;
    wstring m_name;
    wstring m_description;
};
