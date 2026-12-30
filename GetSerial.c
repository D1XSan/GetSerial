#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <conio.h>

static int copy_to_clipboard(const char *s) {
    size_t n = strlen(s) + 1;
    HGLOBAL h = GlobalAlloc(GMEM_MOVEABLE, n);
    if (!h) return 0;
    void *p = GlobalLock(h);
    if (!p) { GlobalFree(h); return 0; }
    memcpy(p, s, n);
    GlobalUnlock(h);
    if (!OpenClipboard(GetConsoleWindow())) { GlobalFree(h); return 0; }
    int ok = EmptyClipboard() && SetClipboardData(CF_TEXT, h) != NULL;
    CloseClipboard();
    if (!ok) GlobalFree(h);
    return ok;
}

int main(void) {
    char serial[256] = "";
    FILE *f = _popen("%SystemRoot%\\System32\\WindowsPowerShell\\v1.0\\powershell.exe -NoProfile -Command "
                     "\"(Get-CimInstance -ClassName Win32_BIOS).SerialNumber\"", "r");
    if (f) {
        if (!fgets(serial, sizeof serial, f)) serial[0] = '\0';
        if (_pclose(f) != 0) serial[0] = '\0';
    }
    serial[strcspn(serial, "\r\n")] = '\0';

    if (!serial[0]) {
        printf("Could not read the serial number.\n\nPress any key to close...");
        _getch();
        return 1;
    }

    printf("SerialNumber: %s\n\nPress C to copy it, or any other key to close...", serial);
    int k = _getch();
    if (k == 'c' || k == 'C') {
        printf(copy_to_clipboard(serial) ? "\nCopied to clipboard." : "\nCopy failed.");
        printf("\nPress any key to close...");
        _getch();
    }
    return 0;
}
