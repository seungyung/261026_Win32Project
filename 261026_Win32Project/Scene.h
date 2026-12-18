#pragma once
#include "Object.h"

using std::make_unique;
using std::forward;

//class Object;
// 지연 - 삭제, 추가, 씬 변경
template<typename T>
concept ObjectType = std::is_convertible_v<T*, Object*>;
struct PendingObject
{
	std::unique_ptr<Object> obj;
	Layer layer;
};
class Scene
{
public:
	Scene() = default;
	virtual  ~Scene();
	Scene(const Scene&) = delete;
	Scene& operator =(const Scene&) = delete;
public:
	virtual void Init() = 0; // abstract
	void Update();
	void Render(HDC hdc);
	void Release();
	void RemoveDeadObjects();
	void FixedUpdate(float dt);
	// true면 창 해상도(SCALE 배)로 직접 렌더링 - 도형/글자가 확대로 깨지지 않음
	bool IsHighResolution() const { return m_highResolution; }
protected:
	void SetHighResolution(bool highResolution) { m_highResolution = highResolution; }
protected:
	virtual void OnUpdate() {}
	virtual void OnRender(HDC hdc) {}
	virtual void OnRelease() {}
public:
	template<ObjectType T, typename... Args>
	T* AddObject(Layer layer, Args&&... args)
	{
		//T* obj = new T;
		auto obj = make_unique<T>(forward<Args>(args)...);
		T* rawPtr = obj.get();
		rawPtr->SetLayer(layer);
		//m_objects[(UINT)layer].push_back(std::move(obj));
		m_pendingObjs.push_back({ std::move(obj), layer});
		return rawPtr;
	}
	void Flush();
private:
	//vector<Object*> m_objects[(UINT)(Layer::END)];
	vector<std::unique_ptr<Object>> m_objects[(UINT)(Layer::END)];
	vector<PendingObject> m_pendingObjs;
	bool m_highResolution = false;
};

