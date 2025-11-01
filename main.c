#include <Windows.h>
#include <conio.h>
#include <stdio.h>

HHOOK hHook;

// The callback that gets called for every key event
LRESULT CALLBACK KeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    POINT p;
    INPUT input = {0};

    if (nCode == HC_ACTION) {
        KBDLLHOOKSTRUCT *kbd = (KBDLLHOOKSTRUCT *)lParam;

        if (wParam == WM_KEYDOWN) {

            // Checking for hoverboard request first
            if (kbd->vkCode == 32) {

                for (int i = 0; i < 2; i++) {
                    // Simulate left mouse button down
                    input.type = INPUT_MOUSE;
                    input.mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
                    SendInput(1, &input, sizeof(INPUT));
                    Sleep(1);
                    
                    // Simulate left mouse button up
                    input.mi.dwFlags = MOUSEEVENTF_LEFTUP;
                    SendInput(1, &input, sizeof(INPUT));
                }
            }

            // Checking for exit request
            else if (kbd->vkCode == 46) {
                printf("Terminating Subway Surfers keyboard controls...");
                PostQuitMessage(0);
            }

            // Simulate left mouse button down
            input.type = INPUT_MOUSE;
            input.mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
            SendInput(1, &input, sizeof(INPUT));

            // Fetching current cursor position
            GetCursorPos(&p);

            if (kbd->vkCode == 87 || kbd->vkCode == 38) {

                for (int i = 1; i <= 200; i += 20) {
                    // Move the cursor to screen coordinates (500, 300)
                    SetCursorPos(p.x, p.y - i);

                    Sleep(1);
                }
            }
            else if (kbd->vkCode == 83 || kbd->vkCode == 40) {
                for (int i = 1; i <= 200; i += 20) {
                    // Move the cursor to screen coordinates (500, 300)
                    SetCursorPos(p.x, p.y + i);

                    Sleep(1);
                }
            }
            else if (kbd->vkCode == 68 || kbd->vkCode == 39) {
                for (int i = 1; i <= 200; i += 20) {
                    // Move the cursor to screen coordinates (500, 300)
                    SetCursorPos(p.x + i, p.y);

                    Sleep(1);
                }
            }
            else if (kbd->vkCode == 65 || kbd->vkCode == 37) {
                for (int i = 1; i <= 200; i += 20) {
                    // Move the cursor to screen coordinates (500, 300)
                    SetCursorPos(p.x - i, p.y);

                    Sleep(1);
                }
            }
        
            // Simulate left mouse button up
            input.mi.dwFlags = MOUSEEVENTF_LEFTUP;
            SendInput(1, &input, sizeof(INPUT));
        
            // Replacing cursor back to the original position
            SetCursorPos(p.x, p.y);
        }
    }

    return CallNextHookEx(hHook, nCode, wParam, lParam);
}

int main() {
    MSG msg;
    char ch;

    // Install the global low-level keyboard hook
    hHook = SetWindowsHookEx(WH_KEYBOARD_LL, KeyboardProc, NULL, 0);

    if (hHook == NULL) {
        printf("Failed to install hook!\n");
        return 1;
    }
    printf("Subway Surfers Keyboard Controls are now running...\n");
    printf("Press Delete Key to terminate the program!\n");
    while (GetMessage(&msg, NULL, 0, 0)) { }

    UnhookWindowsHookEx(hHook);

    return 0;
}