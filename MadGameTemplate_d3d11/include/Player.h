#pragma once
#include <wrl/client.h>
#include <d3d11.h>

#include "Entity.h"

#include "Sprite.h"

class Player : public Entity
{
	Sprite texture;

	float x = 0;
	float y = 0;

public:
	Player();
	~Player();

	void Spawn() override;

	void Think(const float deltatime) override;
	void Render() override;

};