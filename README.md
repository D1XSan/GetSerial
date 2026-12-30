**Please note this was created using cloud based AI Tools.**

# GetSerial
A small Windows tool that shows your PC's BIOS serial number
and lets you copy it to the clipboard.

## Use
Run GetSerial.exe, then press C to copy, or any other key to close.
The exe is unsigned, so Windows may show a warning.

## Build
zig cc -target x86_64-windows-gnu -O2 -s GetSerial.c -luser32 -o GetSerial.exe

## Screenshot

![GetSerial showing the copy option](screenshot.png)

## Verify

Signed with GPG key `DE90CBB5E4CAA7FC7EB6F36F777C667F2A9F03FE`.
