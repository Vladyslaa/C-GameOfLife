#include "../include/framework.h"
#include "../include/Main.h"

int APIENTRY WinMain (
    _In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPSTR lpCmdLine,
    _In_ int nCmdShow
) {
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    InputDialogData inpData = {0};
    DialogBoxParam(hInst, MAKEINTRESOURCE(IDD_DIALOG1), NULL, InputDialogProc, (LPARAM)&inpData);

    init(inpData.outp1, inpData.outp2);

	float aspect_ratio = (float)inpData.outp1 / (float)inpData.outp2;
    window_width = 1920;
    window_height = 1080;

    if (aspect_ratio > 1.0f) {
        window_height = (int)((float)window_width / aspect_ratio);
    } else {
        window_width = (int)((float)window_height * aspect_ratio);
	}

    LoadString(hInstance, IDS_APP_TITLE, szTitle, sizeof(szTitle));
    LoadString(hInstance, IDC_CGAMEOFLIFE, szWindowClass, sizeof(szWindowClass));
    MyRegisterClass(hInstance);

    if (!InitInstance(hInstance, nCmdShow)) {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_CGAMEOFLIFE));

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int) msg.wParam;
}

ATOM MyRegisterClass(HINSTANCE hInstance) {
    WNDCLASSEX wcex;
    ZeroMemory(&wcex, sizeof(wcex));

    wcex.cbSize         = sizeof(WNDCLASSEX);
    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_LOGO));
    wcex.hCursor        = LoadCursor(NULL, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCE(IDI_LOGO);
    wcex.lpszClassName  = szWindowClass;

    return RegisterClassEx(&wcex);
}

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow) {
   hInst = hInstance;

   RECT rc = { 0, 0, window_width, window_height };
   AdjustWindowRect(&rc, WS_OVERLAPPEDWINDOW, FALSE);

   const int width = rc.right - rc.left;
   const int height = 60 + rc.bottom - rc.top;

   HWND hWnd = CreateWindow (
       szWindowClass, szTitle,
       WS_OVERLAPPEDWINDOW, 
       CW_USEDEFAULT, CW_USEDEFAULT,
       width, height,
       NULL, NULL, hInstance, NULL
   );

   if (!hWnd) {
      return FALSE;
   }

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   return TRUE;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_COMMAND: {
            const int wmId = LOWORD(wParam);
            switch (wmId)
            {
                case IDM_ABOUT: {
                    DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                    break;
                }
                case IDM_EXIT: {
                    DestroyWindow(hWnd);
                    break;
                }
                case IDB_STOP: {
					KillTimer(hWnd, IDT_GAME_TIMER);
                    break;
                }
                case IDB_HALF_SPEED: {
                    SetTimer(hWnd, IDT_GAME_TIMER, DEFAULT_SPEED_MS * 2, NULL);
                    break;
                }
                case IDB_START: {
                    SetTimer(hWnd, IDT_GAME_TIMER, DEFAULT_SPEED_MS, NULL);
                    break;
                }
                case IDB_DOUBLE_SPEED: {
                    SetTimer(hWnd, IDT_GAME_TIMER, DEFAULT_SPEED_MS / 2, NULL);
                    break;
                }
                case IDB_TRIPLE_SPEED: {
                    SetTimer(hWnd, IDT_GAME_TIMER, DEFAULT_SPEED_MS / 3, NULL);
                    break;
                }
                case IDB_CLEAR: {
					clear();
                    break;
                }
                case IDB_GENERATE_RANDOM: {
					generate_random();
                    break;
                }
                default:
                    return DefWindowProc(hWnd, message, wParam, lParam);
            }
            break;
        }
        case WM_TIMER: {
            switch (wParam) {
                case IDT_WINDOW_TIMER: {
                    const HDC hdc = GetDC(hWnd);

                    for (int y = 0; y < size_y; ++y) {
                        for (int x = 0; x < size_x; ++x) {
                            const size_t index = (y * size_x + x);
                            pixels[index] = (map[index] == 0) ? 0xFFFFFFFF : 0xFF000000;
                        }
                    }

                    StretchDIBits ( hdc,
                        0, 60, window_width, window_height,
                        0, 0, size_x, size_y,
                        pixels, &bmi, DIB_RGB_COLORS, SRCCOPY
                    );

                    ReleaseDC(hWnd, hdc);
                    break;
                }
                case IDT_GAME_TIMER:
                    update();
                    break;
			}
            break;
        }
        case WM_DESTROY: {
            KillTimer(hWnd, IDT_WINDOW_TIMER); 
            KillTimer(hWnd, IDT_GAME_TIMER);
            PostQuitMessage(0);
            break;
        }
        case WM_CREATE: {
            const HWND hPanel = CreateWindowA(
                "STATIC", NULL,
                WS_CHILD | WS_VISIBLE | SS_BLACKFRAME,
                0, 0, window_width, 60,
                hWnd, (HMENU)IDP_TOOLS,
                ((LPCREATESTRUCT)lParam)->hInstance,
                NULL
            );

            const button_context buttons[] = {
                { 10, 5, 60, 50, "0.0x", IDB_STOP, IDI_PAUSE, 48, 48 },
                { 80, 5, 60, 50, "0.5x", IDB_HALF_SPEED, IDI_HALFSPEED, 48, 48 },
                { 150, 5, 60, 50, "1.0x", IDB_START, IDI_PLAY, 48, 48 },
                { 220, 5, 60, 50, "2.0x", IDB_DOUBLE_SPEED, IDI_DOUBLESPEED, 48, 48 },
                { 290, 5, 60, 50, "3.0x", IDB_TRIPLE_SPEED, IDI_TRIPLESPEED, 48, 48 },
                { 380, 5, 60, 50, "Clear", IDB_CLEAR, IDI_TRASHCAN, 48, 48 },
                { 450, 5, 60, 50, "Generate", IDB_GENERATE_RANDOM, IDI_DICE, 32, 32 },
                { NULL }
			};
			button_context* b = buttons;

            for (; b->id; ++b) {
                CreateWindowA (
                    "BUTTON", b->name,
                    WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON | BS_ICON,
                    b->pos_x, b->pos_y,
                    b->size_x, b->size_y,
                    hWnd, (HMENU)b->id,
                    ((LPCREATESTRUCT)lParam)->hInstance,
                    NULL
                );
                const HICON hIcon = (HICON)LoadImageA (
                    ((LPCREATESTRUCT)lParam)->hInstance,
                    MAKEINTRESOURCEA(b->img), IMAGE_ICON,
                    b->img_width, b->img_height,
                    LR_DEFAULTCOLOR
                );
                SendMessageA(
                    GetDlgItem(hWnd, b->id),
                    BM_SETIMAGE,
                    IMAGE_ICON,
                    (LPARAM)hIcon
                );
            }
           
            ZeroMemory(&bmi, sizeof(bmi));
            bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            bmi.bmiHeader.biWidth = size_x;
            bmi.bmiHeader.biHeight = -(int)size_y;
            bmi.bmiHeader.biPlanes = 1;
            bmi.bmiHeader.biBitCount = 32;
            bmi.bmiHeader.biCompression = BI_RGB;

            hBitmap = CreateDIBSection(NULL, &bmi, DIB_RGB_COLORS, (void**)&pixels, NULL, 0);

            SetTimer(hWnd, IDT_GAME_TIMER, DEFAULT_SPEED_MS, NULL);
            SetTimer(hWnd, IDT_WINDOW_TIMER, 17, NULL);
            break;
        }
        case WM_MOUSEMOVE: {
			if (!is_drawing && !is_erasing) break;

            const size_t cx = LOWORD(lParam);
            const size_t cy = HIWORD(lParam) - panel_height;

            const size_t mx = (cx * size_x) / window_width;
            const size_t my = ((cy * size_y) / window_height);

            if (is_erasing) {
                remove_cell(mx, my);
            } else {
			    place_cell(mx, my);
            }

            break;
        }
        case WM_LBUTTONDOWN: {
            is_drawing = TRUE;

            const size_t cx = LOWORD(lParam);
            const size_t cy = HIWORD(lParam) - panel_height;

            const size_t mx = (cx * size_x) / window_width;
            const size_t my = (cy * size_y) / window_height;

            place_cell(mx, my);

            break;
        }
        case WM_LBUTTONUP: {
            is_drawing = FALSE;
            break;
        }
        case WM_RBUTTONDOWN: {
            is_erasing = TRUE;

            const size_t cx = LOWORD(lParam);
            const size_t cy = HIWORD(lParam) - panel_height;

            const size_t mx = (cx * size_x) / window_width;
            const size_t my = (cy * size_y) / window_height;

            remove_cell(mx, my);

            break;
        }
        case WM_RBUTTONUP: {
            is_erasing = FALSE;
            break;
        }
        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
    }
        
    return 0;
}

INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam) {
    UNREFERENCED_PARAMETER(lParam);
    switch (message) {
        case WM_INITDIALOG:
            return (INT_PTR)TRUE;

        case WM_COMMAND:
            if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL) {
                EndDialog(hDlg, LOWORD(wParam));
                return (INT_PTR)TRUE;
            }
            break;
    }
    return (INT_PTR)FALSE;
}

INT_PTR CALLBACK InputDialogProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_COMMAND:
            switch (LOWORD(wParam)) {
                case IDOK: {
                    InputDialogData* data = (InputDialogData*)GetWindowLongPtr(hDlg, GWLP_USERDATA);
                    if (!data) {
                        MessageBoxA(hDlg, "Internal error: dialog data missing", "Error", MB_OK | MB_ICONERROR);
                        return (INT_PTR)TRUE;
                    }

                    char buf1[8], buf2[8];
                    GetDlgItemTextA(hDlg, IDC_EDIT1, buf1, sizeof(buf1));
                    GetDlgItemTextA(hDlg, IDC_EDIT2, buf2, sizeof(buf2));

                    if (strlen(buf1) == 0 || strlen(buf2) == 0) {
                        MessageBoxA(hDlg, "First or second number is empty", "Error", MB_OK | MB_ICONERROR);
                        return (INT_PTR)TRUE;
                    }
                    for (int i = 0; buf1[i]; ++i) {
                        if (!isdigit((unsigned char)buf1[i])) {
                            MessageBoxA(hDlg, "First number contains invalid character", "Error", MB_OK | MB_ICONERROR);
                            return (INT_PTR)TRUE;
                        }
                    }
                    for (int i = 0; buf2[i]; ++i) {
                        if (!isdigit((unsigned char)buf2[i])) {
                            MessageBoxA(hDlg, "Second number contains invalid character", "Error", MB_OK | MB_ICONERROR);
                            return (INT_PTR)TRUE;
                        }
                    }

                    data->outp1 = (size_t)max(3, atoi(buf1));
                    data->outp2 = (size_t)max(3, atoi(buf2));

                    EndDialog(hDlg, IDOK);
                    return (INT_PTR)TRUE;
                }
            }
            break;
        case WM_CLOSE: {
            free(map);
            free(map_new);

            EndDialog(hDlg, 0);
            exit(0);
            return (INT_PTR)TRUE;
        }
        case WM_INITDIALOG: {
            SetWindowLongPtr(hDlg, GWLP_USERDATA, (LONG_PTR)lParam);
            SendDlgItemMessage(hDlg, IDC_EDIT1, EM_LIMITTEXT, 4, 0);
            SendDlgItemMessage(hDlg, IDC_EDIT2, EM_LIMITTEXT, 4, 0);
            return (INT_PTR)TRUE;
        }
    }
    return (INT_PTR)FALSE;
}
