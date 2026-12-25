/*----------------------------------------------------------
OpenTyping - The Cross platform Open source Vietnamese Keyboard application.

Copyright (C) 2019 Mai Vu Tuyen
Contact: maivutuyen.91@gmail.com
Github: https://github.com/fury-fish/OpenTyping
Fanpage: https://www.facebook.com/OpenKeyVN

This file is belong to the OpenTyping project, Win32 version
which is released under GPL license.
You can fork, modify, improve this program. If you
redistribute your new version, it MUST be open source.
-----------------------------------------------------------*/
#include "stdafx.h"
#include "AppDelegate.h"
#include <Shlobj.h>

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
						_In_opt_ HINSTANCE hPrevInstance,
						_In_ LPWSTR    lpCmdLine,
						_In_ int       nCmdShow)
{
	UNREFERENCED_PARAMETER(hPrevInstance);
	
#if NDEBUG
	//check the program is run as administrator mode
	APP_GET_DATA(vRunAsAdmin, 0);
	if (vRunAsAdmin && !IsUserAnAdmin()) {
		//create admin process; when the user says no, go on without admin
		if (OpenTypingHelper::restartAsAdmin())
			return 1;
	}
#endif
	AppDelegate app;
	return app.run(hInstance, wcsstr(lpCmdLine, RESTART_ARGUMENT) != NULL);
}