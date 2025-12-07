#include <windows.h>
#include <string>
#include <sstream>

HWND hInput, hOutput;
HBRUSH bgBrush, labelBrush, editBrush;

void showMsg(const char* m) { MessageBoxA(NULL, m, "INFO", MB_OK); }

// ====================== CHECK PASSWORD ======================
void checkPassword() {

    char buffer[200];
    GetWindowTextA(hInput, buffer, 200);

    std::string pass = buffer;
    int length = pass.length();
    int flags = 0;

    for (char c : pass) {
        if (isupper(c))
            flags |= (1 << 0);
        else if (islower(c))
            flags |= (1 << 1);
        else if (isdigit(c))
            flags |= (1 << 2);
        else
            flags |= (1 << 3);
    }

    if (length >= 8)
        flags |= (1 << 4);

    std::stringstream out;
    out << "PASSWORD CHECK REPORT:\r\n\r\n";

    out << ((flags & (1 << 0)) ? "✔ Contains Uppercase\r\n" : "✘ Missing Uppercase\r\n");
    out << ((flags & (1 << 1)) ? "✔ Contains Lowercase\r\n" : "✘ Missing Lowercase\r\n");
    out << ((flags & (1 << 2)) ? "✔ Contains Digit\r\n"     : "✘ Missing Digit\r\n");
    out << ((flags & (1 << 3)) ? "✔ Contains Symbol\r\n"    : "✘ Missing Symbol\r\n");
    out << ((flags & (1 << 4)) ? "✔ Length OK (>= 8)\r\n"   : "✘ Too Short (length < 8)\r\n");

    int score = 0;
    for (int i = 0; i < 5; i++)
        if (flags & (1 << i))
            score++;

    out << "\r\nPassword Strength: " << score << " / 5\r\n";

    if (score == 5)
        out << "Result: STRONG PASSWORD\r\n";
    else if (score >= 3)
        out << "Result: MODERATE PASSWORD\r\n";
    else
        out << "Result: WEAK PASSWORD\r\n";

    SetWindowTextA(hOutput, out.str().c_str());
}

// ====================== DRAW BUTTON =========================
void DrawButton(LPDRAWITEMSTRUCT dis, COLORREF color) {
    char text[50];
    GetWindowTextA(dis->hwndItem, text, 50);

    HBRUSH br = CreateSolidBrush(color);
    FillRect(dis->hDC, &dis->rcItem, br);

    SetBkMode(dis->hDC, TRANSPARENT);
    SetTextColor(dis->hDC, RGB(255, 255, 255));

    DrawTextA(dis->hDC, text, -1, (RECT*)&dis->rcItem,
        DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    DeleteObject(br);
}

// ====================== WINDOW PROC =========================
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM w, LPARAM l) {

    switch (msg) {

    case WM_CREATE:
        bgBrush = CreateSolidBrush(RGB(220, 240, 255));
        labelBrush = CreateSolidBrush(RGB(150, 200, 255));
        editBrush = CreateSolidBrush(RGB(255, 255, 255));

        CreateWindowA("STATIC", "ENTER PASSWORD:",
            WS_VISIBLE | WS_CHILD,
            20, 20, 150, 25, hwnd, NULL, NULL, NULL);

        hInput = CreateWindowA("EDIT", "",
            WS_VISIBLE | WS_CHILD | WS_BORDER | ES_PASSWORD,
            180, 20, 200, 25, hwnd, NULL, NULL, NULL);

        CreateWindowA("BUTTON", "CHECK",
            WS_VISIBLE | WS_CHILD | BS_OWNERDRAW,
            400, 20, 80, 30,
            hwnd, (HMENU)1, NULL, NULL);

        hOutput = CreateWindowA("EDIT", "",
            WS_VISIBLE | WS_CHILD | WS_BORDER |
            ES_MULTILINE | ES_AUTOVSCROLL,
            20, 70, 460, 250,
            hwnd, NULL, NULL, NULL);
        break;

    case WM_ERASEBKGND:
    {
        RECT rc;
        GetClientRect(hwnd, &rc);
        FillRect((HDC)w, &rc, bgBrush);
        return TRUE;
    }

    case WM_CTLCOLORSTATIC: return (LRESULT)labelBrush;
    case WM_CTLCOLOREDIT:   return (LRESULT)editBrush;

    case WM_DRAWITEM:
        if (w == 1)
            DrawButton((LPDRAWITEMSTRUCT)l, RGB(0, 120, 255));
        return TRUE;

    case WM_COMMAND:
        if (LOWORD(w) == 1)
            checkPassword();
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    }

    return DefWindowProcA(hwnd, msg, w, l);
}

// ====================== WINMAIN =============================
int WINAPI WinMain(HINSTANCE h, HINSTANCE, LPSTR, int show) {

    WNDCLASSA wc = { 0 };
    wc.hInstance = h;
    wc.lpfnWndProc = WndProc;
    wc.lpszClassName = "PassGUI";
    wc.hbrBackground = CreateSolidBrush(RGB(225, 240, 255));

    RegisterClassA(&wc);

    CreateWindowA("PassGUI", "PASSWORD STRENGTH CHECKER",
        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        350, 150, 520, 380,
        NULL, NULL, h, NULL);

    MSG msg;
    while (GetMessageA(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}