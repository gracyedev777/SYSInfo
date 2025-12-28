#include <Windows.h>
#include "resource.h"
#include "utils.h"

HWND hWnd;
HINSTANCE hInstance;

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_COMMAND:
            if (LOWORD(wParam) == IDC_BTN_PROCESSOS) {
                listarProcessos(hwnd);
            } else if (LOWORD(wParam) == IDC_BTN_JANELAS) {
                listarJanelas(hwnd);
            } else if (LOWORD(wParam) == IDC_BTN_INFO) {
                infoSistema(hwnd);
            }
            break;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    hInstance = hInst;

    WNDCLASS wc = {0};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInst;
    wc.lpszClassName = "SistemaInfo";
    RegisterClass(&wc);

    hWnd = CreateWindow("SistemaInfo", "Sistema Info", WS_OVERLAPPEDWINDOW, 100, 100, 300, 200, NULL, NULL, hInst, NULL);
    ShowWindow(hWnd, nCmdShow);

    CreateWindow("BUTTON", "Listar processos", WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON, 10, 10, 100, 30, hWnd, (HMENU)IDC_BTN_PROCESSOS, hInst, NULL);
    CreateWindow("BUTTON", "Listar janelas", WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON, 120, 10, 100, 30, hWnd, (HMENU)IDC_BTN_JANELAS, hInst, NULL);
    CreateWindow("BUTTON", "Info do sistema", WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON, 10, 50, 100, 30, hWnd, (HMENU)IDC_BTN_INFO, hInst, NULL);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}