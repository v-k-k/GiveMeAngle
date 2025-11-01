#define _WIN32_WINNT 0x0601
#include <windows.h>
#include <iostream>
#include <atomic>
#include <cmath>
#include <thread>
#include <conio.h>
#include <iomanip>

constexpr double PI = 3.14159265358979323846;

static std::atomic<bool> g_running{ true };
static std::atomic<bool> g_tracking{ false };
static POINT g_startPt = { 0, 0 };

double AngleFromUp(int x0, int y0, int x1, int y1) {
    double dx = double(x1 - x0);
    double dy = double(y1 - y0);
    if (dx == 0.0 && dy == 0.0) return 0.0;
    double ang = std::atan2(dx, -dy);
    double deg = ang * 180.0 / PI;
    if (deg < 0) deg += 360.0;
    return deg;
}

LRESULT CALLBACK LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode >= 0) {
        MSLLHOOKSTRUCT* info = reinterpret_cast<MSLLHOOKSTRUCT*>(lParam);
        if (!info) return CallNextHookEx(nullptr, nCode, wParam, lParam);

        switch (wParam) {
        case WM_LBUTTONDOWN:
            g_startPt = info->pt;
            g_tracking = true;
            std::cout << "\nTracking started at (" << g_startPt.x << ", " << g_startPt.y << ")\n";
            break;

        case WM_MOUSEMOVE:
            if (g_tracking) {
                POINT cur = info->pt;
                double angle = AngleFromUp(g_startPt.x, g_startPt.y, cur.x, cur.y);
                std::cout << "\rAngle: " << std::fixed << std::setprecision(2) << angle << " deg   " << std::flush;
            }
            break;

        case WM_LBUTTONUP:
            if (g_tracking) {
                POINT endPt = info->pt;
                double finalAngle = AngleFromUp(g_startPt.x, g_startPt.y, endPt.x, endPt.y);
                g_tracking = false;
                std::cout << "\rFinal angle: " << std::fixed << std::setprecision(2) << finalAngle
                    << " deg                      \n";
            }
            break;

        default:
            break;
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

int AppMain() {
    std::cout << "Global Angle Tracker (console)\n";
    std::cout << "Left-click to set start point and hold to track angle.\n";
    std::cout << "Release left button to finish. Press 'q' to quit.\n\n";

    HHOOK mouseHook = SetWindowsHookEx(WH_MOUSE_LL, LowLevelMouseProc, GetModuleHandle(nullptr), 0);
    if (!mouseHook) {
        std::cerr << "Failed to set mouse hook. Error: " << GetLastError() << "\n";
        return 1;
    }

    // We store the message thread ID so the input thread can post WM_QUIT to this thread
    DWORD msgThreadId = GetCurrentThreadId();

    std::thread inputThread([&]() {
        while (g_running.load()) {
            int ch = _getch();
            if (ch == 'q' || ch == 'Q') {
                g_running = false;
                PostThreadMessage(msgThreadId, WM_QUIT, 0, 0);
                break;
            }
        }
        });

    MSG msg;
    while (g_running.load() && GetMessage(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    if (g_tracking.load()) {
        POINT cur;
        if (GetCursorPos(&cur)) {
            double angle = AngleFromUp(g_startPt.x, g_startPt.y, cur.x, cur.y);
            std::cout << "\nExited while tracking. Last angle: " << std::fixed << std::setprecision(2) << angle << " deg\n";
        }
        g_tracking = false;
    }

    UnhookWindowsHookEx(mouseHook);
    g_running = false;

    if (inputThread.joinable()) inputThread.join();

    std::cout << "Exiting.\n";
    return 0;
}

int main() {
    return AppMain();
}
