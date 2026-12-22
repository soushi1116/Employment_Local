#include "DxLib.h"
#include "Input.h"

int g_ButtonState;
int g_PrevButtonState;

int g_DPadState;
int g_PrevDPadState;

int g_LeftStickX;
int g_LeftStickY;

int g_RightStickX;
int g_RightStickY;

namespace Input
{
	void Init()
	{
		g_ButtonState = 0;
		g_PrevButtonState = 0;

		g_LeftStickX = 0;
		g_LeftStickY = 0;
	}

	void Update()
	{
		g_PrevButtonState = g_ButtonState;
		g_ButtonState = 0;

		g_PrevDPadState = g_DPadState;
		g_DPadState = 0;

		if (GetJoypadInputState(DX_INPUT_PAD1) & PAD_INPUT_B)
		{
			g_ButtonState |= BUTTON_B;
		}
		if (GetJoypadInputState(DX_INPUT_PAD1) & PAD_INPUT_A)
		{
			g_ButtonState |= BUTTON_A;
		}
		if (GetJoypadInputState(DX_INPUT_PAD1) & PAD_INPUT_X)
		{
			g_ButtonState |= BUTTON_Y;
		}
		if (GetJoypadInputState(DX_INPUT_PAD1) & PAD_INPUT_C)
		{
			g_ButtonState |= BUTTON_X;
		}
		if (GetJoypadInputState(DX_INPUT_PAD1) & (1 << 9))
		{
			g_ButtonState |= BUTTON_RB;
		}
		if (GetJoypadInputState(DX_INPUT_PAD1) & (1 << 8))
		{
			g_ButtonState |= BUTTON_LB;
		}


		if (GetJoypadInputState(DX_INPUT_PAD1) & PAD_INPUT_UP)
		{
			g_DPadState |= D_PAD_UP;
		}
		if (GetJoypadInputState(DX_INPUT_PAD1) & PAD_INPUT_DOWN)
		{
			g_DPadState |= D_PAD_DOWN;
		}
		if (GetJoypadInputState(DX_INPUT_PAD1) & PAD_INPUT_RIGHT)
		{
			g_DPadState |= D_PAD_RIGHT;
		}
		if (GetJoypadInputState(DX_INPUT_PAD1) & PAD_INPUT_LEFT)
		{
			g_DPadState |= D_PAD_LEFT;
		}
	}

	void Draw()
	{
		DrawFormatString(0, 0, GetColor(255, 255, 255), "%d", GetJoypadInputState(DX_INPUT_PAD1), TRUE);
	}

	void Fin()
	{

	}

	// Button
	bool IsInputButton(InputButton key)
	{
		return g_ButtonState & key;
	}

	bool IsTriggerButton(InputButton key)
	{
		return (g_ButtonState & key) && !(g_PrevButtonState & key);
	}

	bool IsReleaseButton(InputButton key)
	{
		return !(g_ButtonState & key) && (g_PrevButtonState & key);
	}

	bool IsHoldButton(InputButton key)
	{
		return (g_ButtonState & key) && (g_PrevButtonState & key);
	}

	// DPad
	bool IsInputDPad(InputDPad dPad)
	{
		return g_DPadState & dPad;
	}

	bool IsTriggerDPad(InputDPad dPad)
	{
		return (g_DPadState & dPad) && !(g_PrevDPadState & dPad);
	}

	bool IsReleaseDPad(InputDPad dPad)
	{
		return !(g_DPadState & dPad) && (g_PrevDPadState & dPad);
	}

	bool IsHoldDPad(InputDPad dPad)
	{
		return (g_DPadState & dPad) && (g_PrevDPadState & dPad);
	}

	// LeftStick
	int GetLeftStickX()
	{
		GetJoypadAnalogInput(&g_LeftStickX, &g_LeftStickY, DX_INPUT_PAD1);

		return g_LeftStickX;
	}

	int GetLeftStickY()
	{
		GetJoypadAnalogInput(&g_LeftStickX, &g_LeftStickY, DX_INPUT_PAD1);

		return g_LeftStickY;
	}

	// RightStick
	int GetRightStickX()
	{
		GetJoypadAnalogInputRight(&g_RightStickX, &g_RightStickY, DX_INPUT_PAD1);

		return g_RightStickX;
	}

	int GetRightStickY()
	{
		GetJoypadAnalogInputRight(&g_RightStickX, &g_RightStickY, DX_INPUT_PAD1);

		return g_RightStickY;
	}
}