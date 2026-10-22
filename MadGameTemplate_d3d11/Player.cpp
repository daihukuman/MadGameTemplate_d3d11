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

void Player::Spawn() {
    ID3D11Buffer* vertexBuffer = nullptr;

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

    D3D11_INPUT_ELEMENT_DESC layout[] = {
    {
        "SV_POSITION", 0,
        DXGI_FORMAT_R32G32B32_FLOAT,
        0, 0,
        D3D11_INPUT_PER_VERTEX_DATA, 0
    },
    {
        "TEXCOORD", 0,
        DXGI_FORMAT_R32G32_FLOAT,
        0, 12,
        D3D11_INPUT_PER_VERTEX_DATA, 0
    }
    };

    ID3D11InputLayout* inputLayout = nullptr;

    

    ID3D11SamplerState* sampler = nullptr;

    D3D11_SAMPLER_DESC samplerDesc{};

    samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
    samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
    samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;

    HRESULT hr = Shared_data::Direct3D::device->CreateSamplerState(
        &samplerDesc,
        &sampler
    );

    auto context = Shared_data::Direct3D::context;

    UINT stride = sizeof(Vertex);
    UINT offset = 0;

    context->IASetInputLayout(inputLayout);
    context->IASetVertexBuffers(
        0, 1, &vertexBuffer, &stride, &offset
    );
    context->IASetPrimitiveTopology(
        D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST
    );

    context->VSSetShader(Shared_data::Direct3D::Shader::TextureVS, nullptr, 0);
    DXUtil::SetSRV(texture.Get(), Shared_data::Direct3D::Shader::TextureFS);

    context->PSSetSamplers(0, 1, &sampler);

}
