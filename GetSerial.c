#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int rc = system("%SystemRoot%\\System32\\WindowsPowerShell\\v1.0\\powershell.exe -NoProfile -Command "
                    "\"Get-CimInstance -ClassName Win32_BIOS | Select-Object SerialNumber | Format-Table -AutoSize\"");
    if (rc != 0) printf("\nPowerShell failed (exit code %d).\n", rc);
    printf("\nPress Enter to close...");
    getchar();
    return rc;
}
