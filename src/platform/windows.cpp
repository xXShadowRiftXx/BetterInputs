#include <Geode/Geode.hpp>
#include <Windows.h>

#include "BetterTextInputNode.hpp"
#include "utils.hpp"

using namespace geode::prelude;

static WNDPROC s_origWndProc = nullptr;

static LRESULT CALLBACK customWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	if (!g_selectedInput) {
		return CallWindowProcW(s_origWndProc, hwnd, msg, wParam, lParam);
	}

	if (msg == WM_KEYDOWN || msg == WM_SYSKEYDOWN)
	{
		bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
		bool shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
		bool isRepeat = (lParam & (1 << 30)) != 0;

		if (!ctrl && !shift)
		{
			switch (wParam)
			{
				case VK_ESCAPE:
					if (!BI::geode::get<bool>("alternate-deselect")) {
						g_selectedInput->deselectInput();
						return 0;
					}
					break;

				case VK_BACK:
				case VK_DELETE:
					g_selectedInput->onDelete(false, wParam == VK_DELETE);
					return 0;

				default:
					break;
			}
		}

		switch (wParam)
		{
			case VK_UP:
				g_selectedInput->onUpArrowKey(shift);
				return 0;

			case VK_DOWN:
				g_selectedInput->onDownArrowKey(shift);
				return 0;

			case VK_RIGHT:
				g_selectedInput->onRightArrowKey(ctrl, shift);
				return 0;

			case VK_LEFT:
				g_selectedInput->onLeftArrowKey(ctrl, shift);
				return 0;

			default:
				break;
		}

		if (ctrl && !shift)
		{
			switch (wParam)
			{
				case 'A':
					if (!isRepeat) g_selectedInput->highlightFromToPos(0, -1);
					return 0;

				case VK_INSERT:
				case 'C':
					if (!isRepeat) g_selectedInput->onCopy();
					return 0;

				case 'V':
					g_selectedInput->onPaste();
					return 0;

				case 'X':
					if (!isRepeat) g_selectedInput->onCut();
					return 0;

				case VK_BACK:
				case VK_DELETE:
					g_selectedInput->onDelete(true, wParam == VK_DELETE);
					return 0;

				default:
					break;
			}
		}

		if (!isRepeat)
		{
			if (!ctrl)
			{
				switch (wParam)
				{
					case VK_HOME:
						g_selectedInput->onHomeKey(shift);
						return 0;

					case VK_END:
						g_selectedInput->onEndKey(shift);
						return 0;

					default:
						break;
				}
			}

			if (shift && !ctrl && wParam == VK_INSERT)
			{
				g_selectedInput->onPaste();
				return 0;
			}
		}
	}
	else if (msg == WM_LBUTTONDOWN || msg == WM_LBUTTONUP)
	{
		LRESULT res = CallWindowProcW(s_origWndProc, hwnd, msg, wParam, lParam);

		if (g_selectedInput)
		{
			if (msg == WM_LBUTTONDOWN)
			{
				CCSize winSize = CCDirector::sharedDirector()->getWinSize();
				CCPoint mousePos = BI::cocos::getMousePosition();

				CCTouch touch{};
				touch.setTouchInfo(0, mousePos.x, winSize.height - mousePos.y);

				g_selectedInput->useUpdateBlinkPos(true);
				g_selectedInput->ccTouchBegan(&touch, nullptr);
			}
			else
			{
				g_selectedInput->useUpdateBlinkPos(false);
			}
		}

		return res;
	}

	return CallWindowProcW(s_origWndProc, hwnd, msg, wParam, lParam);
}

$on_mod(Loaded) {
	Loader::get()->queueInMainThread([] {
		HWND hwnd = GetActiveWindow();
		if (!hwnd) {
			hwnd = FindWindowW(nullptr, L"Geometry Dash");
		}
		if (hwnd && !s_origWndProc) {
			s_origWndProc = reinterpret_cast<WNDPROC>(
				SetWindowLongPtrW(hwnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(customWndProc))
			);
		}
	});
}
