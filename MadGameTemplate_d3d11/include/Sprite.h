#pragma once
#include <d3d11.h>
#include <DirectXMath.h>

#include "Vertex.h"

class Sprite
{

	ID3D11Texture2D* texture = nullptr;

	ID3D11SamplerState* sampler = nullptr;
	ID3D11Buffer* vertexBuffer = nullptr;
	ID3D11ShaderResourceView* srv = nullptr;

	Vertex vertices[6] = {
		{ -0.5f,  0.5f, 0.0f,  0.0f, 0.0f },
		{  0.5f,  0.5f, 0.0f,  1.0f, 0.0f },
		{  0.5f, -0.5f, 0.0f,  1.0f, 1.0f },

		{ -0.5f,  0.5f, 0.0f,  0.0f, 0.0f },
		{  0.5f, -0.5f, 0.0f,  1.0f, 1.0f },
		{ -0.5f, -0.5f, 0.0f,  0.0f, 1.0f }
	};

	DirectX::XMFLOAT2 Size{ .5f, .5f};
	DirectX::XMFLOAT2 Pos{ 0.f, 0.f };

public:

	Sprite();
	~Sprite();

	void SetPosition(float x, float y);
	void SetSize(float width, float height);

	DirectX::XMFLOAT2 GetPosition();
	DirectX::XMFLOAT2 GetSize();

	void UpdateVertices();

	void Render();

};

