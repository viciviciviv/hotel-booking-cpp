#include <windows.h>

// Идентификаторы кнопок
#define ID_BTN_SHOW_ROOMS  1001
#define ID_BTN_EXIT        1002

// Прототип оконной процедуры
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    const wchar_t CLASS_NAME[] = L"HotelWindowClass";

    WNDCLASSW wc = {};
    wc.lpfnWndProc   = WndProc;
    wc.hInstance     = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hCursor       = LoadCursor(NULL, IDC_ARROW);

    if (!RegisterClassW(&wc)) {
        MessageBoxW(NULL, L"Failed to register window class", L"Error", MB_ICONERROR);
        return 0;
    }

    HWND hwnd = CreateWindowExW(
        0,
        CLASS_NAME,
        L"Hotel Booking Demo (WinAPI)",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 400, 200,
        NULL,
        NULL,
        hInstance,
        NULL
    );

    if (!hwnd) {
        MessageBoxW(NULL, L"Failed to create window", L"Error", MB_ICONERROR);
        return 0;
    }

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    // Цикл сообщений
    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return (int)msg.wParam;
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    static HWND hBtnShowRooms;
    static HWND hBtnExit;

    switch (msg) {
    case WM_CREATE:
        // Кнопка "Show rooms"
        hBtnShowRooms = CreateWindowW(
            L"BUTTON",
            L"Show rooms",
            WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
            30, 50, 120, 30,
            hwnd,
            (HMENU)ID_BTN_SHOW_ROOMS,
            (HINSTANCE)GetWindowLongPtr(hwnd, GWLP_HINSTANCE),
            NULL
        );

        // Кнопка "Exit"
        hBtnExit = CreateWindowW(
            L"BUTTON",
            L"Exit",
            WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
            200, 50, 120, 30,
            hwnd,
            (HMENU)ID_BTN_EXIT,
            (HINSTANCE)GetWindowLongPtr(hwnd, GWLP_HINSTANCE),
            NULL
        );
        break;

    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case ID_BTN_SHOW_ROOMS:
            MessageBoxW(
                hwnd,
                L"Here we will show hotel rooms.\n(Backend already works in console app.)",
                L"Rooms",
                MB_OK | MB_ICONINFORMATION
            );
            break;

        case ID_BTN_EXIT:
            PostMessageW(hwnd, WM_CLOSE, 0, 0);
            break;
        }
        break;

    case WM_CLOSE:
        if (MessageBoxW(hwnd, L"Exit application?", L"Confirm",
                        MB_OKCANCEL | MB_ICONQUESTION) == IDOK) {
            DestroyWindow(hwnd);
        }
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }

    return 0;
}