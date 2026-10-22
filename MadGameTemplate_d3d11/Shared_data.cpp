#include "Shared_data.h"

// Input
wchar_t Shared_data::Input::p_keys[256] = {};

bool Shared_data::Input::Mouse::p_Lbutton = false;
bool Shared_data::Input::Mouse::p_Rbutton = false;

// Direct3D
ID3D11Device* Shared_data::Direct3D::p_device = nullptr;
ID3D11DeviceContext* Shared_data::Direct3D::p_context = nullptr;
IDXGISwapChain* Shared_data::Direct3D::p_swapchain = nullptr;
ID3D11RenderTargetView* Shared_data::Direct3D::p_Rendertarget = nullptr;

// Shader
ID3D11PixelShader* Shared_data::Direct3D::Shader::p_TextureFS = nullptr;
ID3D11VertexShader* Shared_data::Direct3D::Shader::p_TextureVS = nullptr;
ID3D11InputLayout* Shared_data::Direct3D::Shader::p_TextureLayout = nullptr;