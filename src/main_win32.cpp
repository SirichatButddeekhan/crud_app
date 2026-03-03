#include <windows.h>
HWND g_edit = NULL;



/* This is where all the input to the window goes to */
HWND textfield,button,textbox;
LRESULT CALLBACK WndProc(HWND hwnd, UINT Message, WPARAM wParam, LPARAM lParam) {
	switch(Message) {
		
		/* Upon destruction, tell the main thread to stop */
		case WM_CREATE:
			textfield = CreateWindow("STATIC","WELCOME TO CRUD APPLICATION", WS_VISIBLE | WS_CHILD | WS_BORDER , (1920 - 250)/2, (1080/2) - 120, 250, 30 ,hwnd,NULL,NULL,NULL);
			button = CreateWindow("BUTTON","CREATE",WS_VISIBLE | WS_CHILD | WS_BORDER,
            (1920 - 200)/2, (1080/2) - 60, 200, 30,
            hwnd, (HMENU) 1, NULL, NULL);
			button = CreateWindow("BUTTON","READ",WS_VISIBLE | WS_CHILD | WS_BORDER,
            (1920 - 200)/2, (1080/2) - 10, 200, 30,
            hwnd, (HMENU) 2, NULL, NULL);
			button = CreateWindow("BUTTON","UPDATE",WS_VISIBLE | WS_CHILD | WS_BORDER,
            (1920 - 200)/2, (1080/2) + 40, 200, 30,
            hwnd, (HMENU) 3, NULL, NULL);
			button = CreateWindow("BUTTON","DELETE",WS_VISIBLE | WS_CHILD | WS_BORDER,
            (1920 - 200)/2, (1080/2) + 90, 200, 30,
            hwnd, (HMENU) 4, NULL, NULL);
				break;

		case WM_COMMAND:
			switch (LOWORD(wParam)){
				case 1:
					CreateWindowEx(
					WS_EX_CLIENTEDGE,
					"WindowClass",
					"CREATE MENU",
					WS_OVERLAPPEDWINDOW | WS_VISIBLE,
					300, 200, 500, 400,
					NULL, NULL,
					GetModuleHandle(NULL),
					(LPVOID)1
				);
            	break;
					break;
				case 2:
					break;
				case 3:
					break;
				case 4:
					break;
			

			}
		 break;
			
		case WM_DESTROY: {
			PostQuitMessage(0);
			break;
		}
		
		/* All other messages (a lot of them) are processed using default procedures */
		default:
			return DefWindowProc(hwnd, Message, wParam, lParam);
	}
	return 0;
}

/* The 'main' function of Win32 GUI programs: this is where execution starts */
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
	WNDCLASSEX wc; /* A properties struct of our window */
	HWND hwnd; /* A 'HANDLE', hence the H, or a pointer to our window */
	MSG msg; /* A temporary location for all messages */

	/* zero out the struct and set the stuff we want to modify */
	memset(&wc,0,sizeof(wc));
	wc.cbSize	 = sizeof(WNDCLASSEX);
	wc.lpfnWndProc	 = WndProc; /* This is where we will send messages to */
	wc.hInstance	 = hInstance;
	wc.hCursor	 = LoadCursor(NULL, IDC_ARROW);
	
	/* White, COLOR_WINDOW is just a #define for a system color, try Ctrl+Clicking it */
	wc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
	wc.lpszClassName = "WindowClass";
	wc.hIcon	 = LoadIcon(NULL, IDI_APPLICATION); /* Load a standard icon */
	wc.hIconSm	 = LoadIcon(NULL, IDI_APPLICATION); /* use the name "A" to use the project icon */

	if(!RegisterClassEx(&wc)) {
		MessageBox(NULL, "Window Registration Failed!","Error!",MB_ICONEXCLAMATION|MB_OK);
		return 0;
	}

	hwnd = CreateWindowEx(WS_EX_CLIENTEDGE,"WindowClass","CRUD APPLICATION",WS_VISIBLE|WS_SYSMENU,
		CW_USEDEFAULT, /* x */
		CW_USEDEFAULT, /* y */
		1920, /* width */
		1080, /* height */
		NULL,NULL,hInstance,NULL);

	if(hwnd == NULL) {
		MessageBox(NULL, "Window Creation Failed!","Error!",MB_ICONEXCLAMATION|MB_OK);
		return 0;
	}

	/*
		This is the heart of our program where all input is processed and 
		sent to WndProc. Note that GetMessage blocks code flow until it receives something, so
		this loop will not produce unreasonably high CPU usage
	*/
	while(GetMessage(&msg, NULL, 0, 0) > 0) { /* If no error is received... */
		TranslateMessage(&msg); /* Translate key codes to chars if present */
		DispatchMessage(&msg); /* Send it to WndProc */
	}
	return msg.wParam;
}