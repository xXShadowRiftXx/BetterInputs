#include <Geode/modify/CCIMEDispatcher.hpp>
#include <Windows.h>

#include "BetterTextInputNode.hpp"

struct BetterCCIMEDispatcher : geode::Modify<BetterCCIMEDispatcher, cocos2d::CCIMEDispatcher>
{
	void dispatchDeleteBackward()
	{
		if (g_selectedInput) return;

		CCIMEDispatcher::dispatchDeleteBackward();
	}

	void dispatchDeleteForward()
	{
		if (g_selectedInput) return;

		CCIMEDispatcher::dispatchDeleteForward();
	}

	void dispatchInsertText(const char* text, int len, cocos2d::enumKeyCodes keyCode)
	{
		if (g_selectedInput)
		{
			if (!text || len <= 0 || static_cast<unsigned char>(text[0]) < 32)
				return;

			// Ignore arrow keys and Ctrl shortcuts that 2.2091 forwards through dispatchInsertText
			if (
				keyCode == cocos2d::KEY_Left ||
				keyCode == cocos2d::KEY_Right ||
				keyCode == cocos2d::KEY_Up ||
				keyCode == cocos2d::KEY_Down ||
				keyCode == cocos2d::KEY_Home ||
				keyCode == cocos2d::KEY_End ||
				(GetKeyState(VK_CONTROL) & 0x8000) != 0 ||
				(GetKeyState(VK_LEFT) & 0x8000) != 0 ||
				(GetKeyState(VK_RIGHT) & 0x8000) != 0 ||
				(GetKeyState(VK_UP) & 0x8000) != 0 ||
				(GetKeyState(VK_DOWN) & 0x8000) != 0
			)
				return;

			return g_selectedInput->insertCharAtPos(g_selectedInput->getCursorPos(), text[0]);
		}

		CCIMEDispatcher::dispatchInsertText(text, len, keyCode);
	}
};
