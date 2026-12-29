#include <windows.h>

/* The toolkit's software window polls keys and mouse buttons system-wide, so
 * typing in another program would play the game. Read them only while a window
 * of this process has focus, like the F1 settings key. */
static SHORT mgspo_focused_key_state(int key) {
    HWND foreground = GetForegroundWindow();
    DWORD process_id = 0;
    if (foreground)
        GetWindowThreadProcessId(foreground, &process_id);
    return process_id == GetCurrentProcessId() ? GetAsyncKeyState(key) : 0;
}

#define GetAsyncKeyState mgspo_focused_key_state
#include "../external/psp-recomp/src/rt/gui.c"
#undef GetAsyncKeyState
