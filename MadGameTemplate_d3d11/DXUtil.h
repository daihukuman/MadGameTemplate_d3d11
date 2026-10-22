#pragma once
#include <Windows.h>
#include <d3d11.h>

#include <stb_image.h>

#include <string>

#include "Shared_data.h"
#include <d3dcompiler.h>

#include <cassert>

class DXUtil
{
public:
	static void LoadTextureFromFile(const std::string& filepath, ID3D11Texture2D** texture) {
		int width, height, channels = 0;

		unsigned char* pixels = stbi_load(
			filepath.c_str(),
			&width,
			&height,
			&channels,
			4
		);

		if (!pixels) {
			return;
		}

		D3D11_TEXTURE2D_DESC desc = {};

		desc.Width = width;
		desc.Height = height;
		desc.MipLevels = 1;
		desc.ArraySize = 1;
		desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		desc.SampleDesc.Count = 1;
		desc.Usage = D3D11_USAGE_DEFAULT;
		desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

		D3D11_SUBRESOURCE_DATA data = {};

		data.pSysMem = pixels;
		data.SysMemPitch = width * 4;

		HRESULT hr = Shared_data::Direct3D::device->CreateTexture2D(
			&desc,
			&data,
			texture
		);

		assert(SUCCEEDED(hr));

		stbi_image_free(pixels);


	}
	static void LoadTextureFromMemory(unsigned char* pData, size_t size, ID3D11Texture2D** texture) {
		int width, height, channels = 0;

		unsigned char* pixels = stbi_load_from_memory(
			pData,
			size,
			&width,
			&height,
			&channels,
			4
		);

		if (!pixels) {
			return;
		}

		D3D11_TEXTURE2D_DESC desc = {};

		desc.Width = width;
		desc.Height = height;
		desc.MipLevels = 1;
		desc.ArraySize = 1;
		desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		desc.SampleDesc.Count = 1;
		desc.Usage = D3D11_USAGE_DEFAULT;
		desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

		D3D11_SUBRESOURCE_DATA data = {};

		data.pSysMem = pixels;
		data.SysMemPitch = width * 4;

		HRESULT hr = Shared_data::Direct3D::device->CreateTexture2D(
			&desc,
			&data,
			texture
		);

		assert(SUCCEEDED(hr));

		stbi_image_free(pixels);
	}

	static ID3DBlob* CompileShader(const wchar_t* shadername,const char* shadertype) {
		ID3DBlob* blob;

		D3DCompileFromFile(
			shadername,
			nullptr,
			nullptr,
			"main",
			shadertype,
			0,
			0,
			&blob,
			nullptr
		);

		if (!blob) {
			return;
		}
		return blob;
	}

	static ID3D11PixelShader* CreatePixelShader(ID3DBlob* blob) {
		ID3D11PixelShader* pixelShader;

		Shared_data::Direct3D::device->CreatePixelShader(
			blob->GetBufferPointer(),
			blob->GetBufferSize(),
			nullptr,
			&pixelShader
		);

		return pixelShader;

	}

	static ID3D11VertexShader* CreateVertexShader(ID3DBlob* blob) {
		ID3D11VertexShader* vertShader;

		Shared_data::Direct3D::device->CreateVertexShader(
			blob->GetBufferPointer(),
			blob->GetBufferSize(),
			nullptr,
			&vertShader
		);

		return vertShader;

	}

	static void SetSRV(ID3D11Texture2D* texture, ID3D11PixelShader* pixelShader) {

		ID3D11ShaderResourceView* srv;

		Shared_data::Direct3D::device->CreateShaderResourceView(
			texture,
			nullptr,
			&srv
		);

		Shared_data::Direct3D::context->PSSetShaderResources(0, 1, &srv);
		Shared_data::Direct3D::context->PSSetShader(pixelShader, nullptr, 0);

		srv->Release();

	}

};

