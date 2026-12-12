#include "Game.h"
#include "DXUtil.h"

#include "Player.h"

Game::Game(HWND hWnd, HINSTANCE hInst) {

	WNDCLASSW wc{};
	wc.lpfnWndProc = Game::WndProc;
	wc.lpszClassName = L"daihukuman_game";
	wc.hInstance = hInst;
	wc.hCursor = LoadCursorW(NULL, (LPCWSTR)IDC_ARROW);

	RegisterClassW(&wc);

	Window = CreateWindowExW(
		0,
		L"daihukuman_game",
		L"Game",
		WS_VISIBLE | WS_CHILD,
		0, 0, 1920, 1080,
		hWnd,
		nullptr,
		hInst,
		this
	);

	SetFocus(Window);

	Shared_data::Window = Window;
	Shared_data::hInstance = hInst;

	DXGI_SWAP_CHAIN_DESC desc{};

	desc.BufferCount = 2;
	desc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	desc.OutputWindow = Window;
	desc.SampleDesc.Count = 1;
	desc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
	desc.Windowed = TRUE;
	desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;

	HRESULT hr = D3D11CreateDeviceAndSwapChain(
		nullptr,
		D3D_DRIVER_TYPE_HARDWARE,
		nullptr,
		0,
		nullptr,
		0,
		D3D11_SDK_VERSION,
		&desc,
		&Shared_data::Direct3D::p_swapchain,
		&Shared_data::Direct3D::p_device,
		nullptr,
		&Shared_data::Direct3D::p_context
	);

	D3D11_VIEWPORT vp{};
	vp.TopLeftX = 0.0f;
	vp.TopLeftY = 0.0f;
	vp.Width = 1920.0f;
	vp.Height = 1080.0f;
	vp.MinDepth = 0.0f;
	vp.MaxDepth = 1.0f;

	Shared_data::Direct3D::context->RSSetViewports(1, &vp);

	ID3D11Texture2D* backBuffer = nullptr;

	hr = Shared_data::Direct3D::swapchain->GetBuffer(
		0,
		__uuidof(ID3D11Texture2D),
		(void**)&backBuffer
	);

	if (FAILED(hr)) {
		MessageBoxW(NULL, L"GetBuffer failed", L"Error", MB_OK);
		return;
	}

	hr = Shared_data::Direct3D::device->CreateRenderTargetView(
		backBuffer,
		nullptr,
		&Shared_data::Direct3D::p_Rendertarget
	);

	Shared_data::Direct3D::context->OMSetRenderTargets(
		1,
		&Shared_data::Direct3D::p_Rendertarget,
		nullptr
	);

	backBuffer->Release();

	if (FAILED(hr)) {
		wchar_t message[128];

		swprintf_s(
			message,
			L"CreateRenderTargetView failed: 0x%08X",
			(unsigned int)hr
		);

		MessageBoxW(NULL, message, L"Direct3D Error", MB_OK);
		return;
	}

	D3D11_INPUT_ELEMENT_DESC layout[] = {
	{
		"POSITION", 0,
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

	ID3DBlob* vsBlob = DXUtil::CompileShader(
		L"MadGameTemplate_d3d11/shaders/TextureVS.hlsl", "vs_5_0"
	);

	ID3DBlob* psBlob = DXUtil::CompileShader(
		L"MadGameTemplate_d3d11/shaders/TextureFS.hlsl", "ps_5_0"
	);

	hr = Shared_data::Direct3D::device->CreateInputLayout(
		layout,
		2,
		vsBlob->GetBufferPointer(),
		vsBlob->GetBufferSize(),
		&Shared_data::Direct3D::Shader::p_TextureLayout
	);

	Shared_data::Direct3D::Shader::p_TextureVS =
		DXUtil::CreateVertexShader(vsBlob);
	Shared_data::Direct3D::Shader::p_TextureFS =
		DXUtil::CreatePixelShader(psBlob);

	psBlob->Release();
	vsBlob->Release();

	Player* player = new Player();
	player->Spawn();
	Shared_data::Entities.push_back(player);

}

Game::~Game() {
	for (Entity* ent : Shared_data::Entities) {
		delete ent;
	}
}

LRESULT Game::WndProc(HWND hWnd, UINT msg, WPARAM wp, LPARAM lp) {
	if (msg == WM_NCCREATE) {
		CREATESTRUCTW* cs = (CREATESTRUCTW*)lp;
		Game* game = (Game*)cs->lpCreateParams;
		game->Window = hWnd;
		SetWindowLongPtrW(hWnd, GWLP_USERDATA, (LONG_PTR)game);
	}
	Game* game = (Game*)GetWindowLongPtrW(hWnd, GWLP_USERDATA);
	switch (msg)
	{
	case WM_CREATE:
	{
		printf("Create\n");
	}
	break;
	case WM_SETFOCUS:
	{
		
	}
	break;
	case WM_PAINT:
	{
		PAINTSTRUCT paintStruct{};
		BeginPaint(hWnd, &paintStruct);
		EndPaint(hWnd, &paintStruct);
	}
	break;
	case WM_MOUSEACTIVATE:
		SetFocus(hWnd);
		return MA_ACTIVATE;
	case WM_KEYDOWN:
	{
		Shared_data::Input::p_keys[wp] = true;
	}
	break;
	case WM_KEYUP:
	{
		Shared_data::Input::p_keys[wp] = false;
	}
	break;
	case WM_LBUTTONDOWN:
	{
		Shared_data::Input::Mouse::p_Lbutton = true;
	}
	break;
	case WM_LBUTTONUP:
	{
		Shared_data::Input::Mouse::p_Lbutton = false;
	}
	break;
	case WM_RBUTTONDOWN:
	{
		Shared_data::Input::Mouse::p_Rbutton = true;
	}
	break;
	case WM_RBUTTONUP:
	{
		Shared_data::Input::Mouse::p_Rbutton = false;
	}
	break;
	default:
		return DefWindowProcW(hWnd, msg, wp, lp);
	}
	return 0;
}

void Game::Think(const float deltatime) {
	for (Entity* ent : Shared_data::Entities) {
		ent->Think(deltatime);
	}
}

void Game::Render() {

	float color[4] = { 0.f, 0.f, 0.f, 1.f };

	Shared_data::Direct3D::context->ClearRenderTargetView(
		Shared_data::Direct3D::Rendertarget, color
	);

	for (Entity* ent : Shared_data::Entities) {
		ent->Render();
	}

	HRESULT hr = Shared_data::Direct3D::swapchain->Present(1, 0);
}