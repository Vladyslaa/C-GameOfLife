#pragma once

#include "../resource.h"
#include "Core.h"

#define MAX_LOADSTRING 100

#define IDT_WINDOW_TIMER 1
#define IDT_GAME_TIMER 2

#define IDP_TOOLS 2000

#define IDB_STOP 1001
#define IDB_HALF_SPEED 1002
#define IDB_START 1003
#define IDB_DOUBLE_SPEED 1004
#define IDB_TRIPLE_SPEED 1005
#define IDB_CLEAR 1006
#define IDB_GENERATE_RANDOM 1007

#define DEFAULT_SPEED_MS 100

HINSTANCE hInst;
char szTitle[MAX_LOADSTRING];
char szWindowClass[MAX_LOADSTRING];

int window_width;
int window_height;
int window_game_width;
int window_game_height;
int panel_height = 60;

BOOL is_drawing = FALSE;
BOOL is_erasing = FALSE;

ATOM MyRegisterClass(HINSTANCE hInstance);
BOOL InitInstance(HINSTANCE, int);
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK About(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK InputDialogProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);

HBITMAP hBitmap;
uint32_t* pixels;
BITMAPINFO bmi;

typedef struct InputDialogData {
    size_t outp1;
    size_t outp2;
} InputDialogData;
