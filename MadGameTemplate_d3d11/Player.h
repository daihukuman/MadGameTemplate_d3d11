#pragma once
#include <wrl/client.h>
#include <d3d11.h>

#include "Entity.h"

class Player : public Entity
{
	ID3D11Texture2D* texture = nullptr;

	ID3D11SamplerState* sampler = nullptr;
	ID3D11Buffer* vertexBuffer = nullptr;
	ID3D11ShaderResourceView* srv = nullptr;

public:
	Player();
	~Player();

	void Spawn() override;

	void Think(const float deltatime) override;
	void Render() override;

};