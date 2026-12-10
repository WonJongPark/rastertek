// ApplicationClass.cpp

#include "ApplicationClass.h"


ApplicationClass::ApplicationClass()
{
	m_Direct3D = nullptr;
	m_Camera = nullptr;
	m_FontShader = 0;
	m_Font = 0;
	m_TextString1 = 0;
	m_TextString2 = 0;
}


ApplicationClass::ApplicationClass(const ApplicationClass& other)
{
}


ApplicationClass::~ApplicationClass()
{
}


bool ApplicationClass::Initialize(int screenWidth, int screenHeight, HWND hwnd)
{
	char testString1[32], testString2[32];
	bool result;
	
	m_Direct3D = new D3DClass;
	if (!m_Direct3D->Initialize(
		screenWidth, screenHeight, VSYNC_ENABLED, hwnd,
		FULL_SCREEN, SCREEN_DEPTH, SCREEN_NEAR))
	{
		MessageBox(hwnd, L"Could not initialize Direct3D", L"Error", MB_OK);
		return false;
	}

	// 중앙 기준 2D 좌표에 맞춰 고정 카메라를 설정함.
	m_Camera = new CameraClass;
	m_Camera->SetPosition(0.0f, 0.0f, -10.0f);
	m_Camera->Render();

	// font shader 객체를 생성하고 초기화한다.
	m_FontShader = new FontShaderClass;
	if (!m_FontShader->Initialize(m_Direct3D->GetDevice(), hwnd))
	{
		MessageBox(hwnd, L"Could not initializer the font shader object.", L"Error", MB_OK);
		return false;
	}
	// font 객체를 생성하고 초기화한다.
	m_Font = new FontClass;

	result = m_Font->Initialize(
		m_Direct3D->GetDevice(),
		m_Direct3D->GetDeviceContext(),
		0
	);
	if (!result)
	{
		return false;
	}

	// strings we want to display를 설정한다.
	strcpy_s(testString1, "Hello");
	strcpy_s(testString2, "Goodbye");

	// first text 객체를 생성하고 초기화.
	m_TextString1 = new TextClass;
	result = m_TextString1->Initialize(
		m_Direct3D->GetDevice(),
		m_Direct3D->GetDeviceContext(),
		screenWidth,
		screenHeight,
		32,
		m_Font,
		testString1,
		10,
		10,
		0.0f,
		1.0f,
		0.0f
	);
	if (!result)
	{
		return false;
	}

	// second text 객체를 생성하고 초기화.
	m_TextString2 = new TextClass;
	result = m_TextString2->Initialize(
		m_Direct3D->GetDevice(),
		m_Direct3D->GetDeviceContext(),
		screenWidth,
		screenHeight,
		32,
		m_Font,
		testString2,
		10,
		50,
		1.0f,
		1.0f,
		0.0f
	);
	if (!result)
	{
		return false;
	}

	return true;
}


void ApplicationClass::Shutdown()
{
	// text string 객체를 해제.
	if (m_TextString2)
	{
		m_TextString2->Shutdown();
		delete m_TextString2;
		m_TextString2 = nullptr;
	}
	if (m_TextString1)
	{
		m_TextString1->Shutdown();
		delete m_TextString1;
		m_TextString1 = nullptr;
	}

	if (m_Font)
	{
		m_Font->Shutdown();
		delete m_Font;
		m_Font = nullptr;
	}

	// font shader 객체를 해제.
	if (m_FontShader)
	{
		m_FontShader->Shutdown();
		delete m_FontShader;
		m_FontShader = nullptr;
	}

	// 카메라 객체를 해제.
	if (m_Camera)
	{
		delete m_Camera;
		m_Camera = nullptr;
	}

	// Direct3D 객체 해제
	if (m_Direct3D)
	{
		m_Direct3D->Shutdown();
		delete m_Direct3D;
		m_Direct3D = nullptr;
	}

	return;
}


bool ApplicationClass::Frame()
{
	bool result;

	// 그래픽 장면을 렌더링.
	result = Render();
	if (!result)
	{
		return false;
	}

	return true;
}


bool ApplicationClass::Render()
{
	XMMATRIX worldMatrix, viewMatrix, orthoMatrix;
	bool result;

	// 장면을 시작하기 위해 버퍼를 지움.
	m_Direct3D->BeginScene(0.0f, 0.0f, 0.0f, 1.0f);

	// 카메라와 d3d 객체에서 월드, 뷰, 투영 행렬을 가져옴.
	m_Direct3D->GetWorldMatrix(worldMatrix);
	m_Camera->GetViewMatrix(viewMatrix);
	m_Direct3D->GetOrthoMatrix(orthoMatrix);

	// 모든 2D 렌더링을 시작하기 위해 Z 버퍼를 끔.
	m_Direct3D->TurnZBufferOff();
	m_Direct3D->EnableAlphaBlending();

	// 폰트 쉐이더를 사용해 첫 번째 텍스트 스트링을 렌더링한다.
	m_TextString1->Render(m_Direct3D->GetDeviceContext());

	result = m_FontShader->Render(m_Direct3D->GetDeviceContext(), m_TextString1->GetIndexCount(), worldMatrix, viewMatrix, orthoMatrix,
		m_Font->GetTexture(), m_TextString1->GetPixelColor());
	if (!result)
	{
		return false;
	}

	// // 폰트 쉐이더를 사용해 두 번째 텍스트 스트링을 렌더링한다.
	m_TextString2->Render(m_Direct3D->GetDeviceContext());

	result = m_FontShader->Render(m_Direct3D->GetDeviceContext(), m_TextString2->GetIndexCount(), worldMatrix, viewMatrix, orthoMatrix,
		m_Font->GetTexture(), m_TextString2->GetPixelColor());
	if (!result)
	{
		return false;
	}
	// 2D 렌더링이 끝났으니 Z 버퍼를 켜고 알파 블렌딩을 끔.
	m_Direct3D->TurnZBufferOn();
	m_Direct3D->DisableAlphaBlending();

	// 렌더링된 장면을 화면에 표시.
	m_Direct3D->EndScene();

	return true;
}
