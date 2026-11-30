#include "Sprite.h"

#include "Shared_data.h"
#include "DXUtil.h"

Sprite::Sprite() {

	DXUtil::LoadTextureFromFile("C:\\Users\\daihu\\Downloads\\13780.jpg", &texture);

	assert(texture != nullptr);

	srv = DXUtil::CreateSRV(texture);

	if (!srv) {
		MessageBoxW(nullptr, L"SRV creation failed", L"Error", MB_OK);
		return;
	}

	D3D11_BUFFER_DESC desc{};
	desc.ByteWidth = sizeof(vertices);
	desc.Usage = D3D11_USAGE_DEFAULT;
	desc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

	D3D11_SUBRESOURCE_DATA data{};
	data.pSysMem = vertices;

	HRESULT hr = Shared_data::Direct3D::device->CreateBuffer(
		&desc,
		&data,
		&vertexBuffer
	);

	assert(SUCCEEDED(hr));

	D3D11_SAMPLER_DESC samplerDesc{};

	samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
	samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;

	Shared_data::Direct3D::device->CreateSamplerState(
		&samplerDesc,
		&sampler
	);

	auto context = Shared_data::Direct3D::context;

	UINT stride = sizeof(Vertex);
	UINT offset = 0;

	context->IASetInputLayout(Shared_data::Direct3D::Shader::TextureLayout);
	context->IASetVertexBuffers(
		0, 1, &vertexBuffer, &stride, &offset
	);
	context->IASetPrimitiveTopology(
		D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST
	);

	context->PSSetShaderResources(0, 1, &srv);

	context->PSSetShader(Shared_data::Direct3D::Shader::TextureFS, nullptr, 0);
	context->VSSetShader(Shared_data::Direct3D::Shader::TextureVS, nullptr, 0);

	context->PSSetSamplers(0, 1, &sampler);
	
}

Sprite::~Sprite() {
	if (texture) {
		texture->Release();
	}
	if (sampler) {
		sampler->Release();
	}
	if (vertexBuffer) {
		vertexBuffer->Release();
	}
	if (srv) {
		srv->Release();
	}
}

void Sprite::SetPosition(float x, float y) {

	Pos.x = x;
	Pos.y = y;

	float top = y;
	float left = x;
	float right = x + Size.x;
	float bottom = y + Size.y;

	vertices[0].x = left;
	vertices[0].y = top;

	vertices[1].x = right;
	vertices[1].y = top;

	vertices[2].x = right;
	vertices[2].y = bottom;

	vertices[3].x = left;
	vertices[3].y = top;

	vertices[4].x = right;
	vertices[4].y = bottom;

	vertices[5].x = left;
	vertices[5].y = bottom;

	Shared_data::Direct3D::context->UpdateSubresource(
		vertexBuffer,
		0,
		nullptr,
		vertices,
		0,
		0
	);
}

void Sprite::SetSize(float width, float height) {

	Size.x = width;
	Size.y = height;

	float top = Pos.y;
	float left = Pos.x;
	float right = Pos.x + width;
	float bottom = Pos.y + height;

	vertices[0].x = left;
	vertices[0].y = top;

	vertices[1].x = right;
	vertices[1].y = top;

	vertices[2].x = right;
	vertices[2].y = bottom;

	vertices[3].x = left;
	vertices[3].y = top;

	vertices[4].x = right;
	vertices[4].y = bottom;

	vertices[5].x = left;
	vertices[5].y = bottom;

	Shared_data::Direct3D::context->UpdateSubresource(
		vertexBuffer,
		0,
		nullptr,
		vertices,
		0,
		0
	);
}

DirectX::XMFLOAT2 Sprite::GetSize() {
	return Size;
}

DirectX::XMFLOAT2 Sprite::GetPosition() {
	return Pos;
}

void Sprite::Render() {

	auto context = Shared_data::Direct3D::context;

	UINT stride = sizeof(Vertex);
	UINT offset = 0;

	context->IASetInputLayout(
		Shared_data::Direct3D::Shader::TextureLayout
	);

	context->IASetVertexBuffers(
		0, 1, &vertexBuffer, &stride, &offset
	);

	context->PSSetShaderResources(0, 1, &srv);
	context->PSSetSamplers(0, 1, &sampler);

	context->VSSetShader(
		Shared_data::Direct3D::Shader::TextureVS,
		nullptr, 0
	);

	context->PSSetShader(
		Shared_data::Direct3D::Shader::TextureFS,
		nullptr, 0
	);

	context->IASetPrimitiveTopology(
		D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST
	);

	Shared_data::Direct3D::context->Draw(6, 0);
}
