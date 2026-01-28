#pragma once
#include "EntityWrapper.h"
#include "../Reseau/Pack.h"
#include "Timer.h"

#define MAX_BALLS 45

struct BallDataToSend // 16 octets
{
	XMFLOAT3 pos; // 12o
	uint32_t id;

	float radius; // 4o
};

struct BallState
{
	BallDataToSend dat;
	XMFLOAT3 dir;
	float speed;

	Timer lifeTime;
	uint32_t ownerID;
};

struct BallGamePack : Pack
{
	uint16_t count;
	BallDataToSend ballData[MAX_BALLS];
};

//CLIENT
class Ball : public EntityWrapper
{
	XMFLOAT3 mPos = {0, 0, 0};
	float mRadius = 0;
	cpu_mesh mMesh;
	cpu_material mMat;
	cpu_particle_emitter* m_pEmitter;

public:
	Ball(float radius, XMFLOAT3 color);
	~Ball();

	void Initialize() override;
	void Update(float dt) override;

	cpu_particle_emitter* GetEmitter() { return m_pEmitter; }
};

