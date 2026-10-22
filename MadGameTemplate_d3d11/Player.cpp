#include "Player.h"
#include "Vertex.h"

#include "DXUtil.h"

#include <cassert>

Vertex vertices[] = {
    // 位置                         UV
    { -0.5f,  0.5f, 0.0f,  0.0f, 0.0f }, // 左上
    {  0.5f,  0.5f, 0.0f,  1.0f, 0.0f }, // 右上
    {  0.5f, -0.5f, 0.0f,  1.0f, 1.0f }, // 右下

    { -0.5f,  0.5f, 0.0f,  0.0f, 0.0f }, // 左上
    {  0.5f, -0.5f, 0.0f,  1.0f, 1.0f }, // 右下
    { -0.5f, -0.5f, 0.0f,  0.0f, 1.0f }  // 左下
};

Player::Player() {};

Player::~Player() {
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

void Player::Spawn() {

    DXUtil::LoadTextureFromFile("C:\\Users\\daihu\\Downloads\\0094.png", &texture);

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

    context->VSSetShader(Shared_data::Direct3D::Shader::TextureVS, nullptr, 0);

    context->PSSetSamplers(0, 1, &sampler);

}

void Player::Think(float deltatime) {
    
}

void Player::Render() {

    auto context = Shared_data::Direct3D::context;

    context->PSSetShaderResources(0, 1, &srv);

    context->PSSetShader(
        Shared_data::Direct3D::Shader::TextureFS,
        nullptr,
        0
    );

    context->Draw(6, 0);
}