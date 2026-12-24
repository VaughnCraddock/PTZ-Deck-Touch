@echo off
rem flash_touch.cmd - esptool direct on the merged factory
rem image at 0x0. The UTF-8 env vars are REQUIRED: esptool
rem 5.6.0 crashes on cp1252 progress prints without them.
set PYTHONIOENCODING=utf-8
set PYTHONUTF8=1
C:\Users\VaughnCraddock\.platformio\penv\Scripts\python.exe -m esptool --chip esp32p4 --port COM7 --baud 921600 write_flash 0x0 C:\dev\ptz-deck-touch\.pio\build\ptz-deck-touch\firmware.factory.bin > C:\dev\ptz-deck-touch\flash.log 2>&1
echo DONE > C:\dev\ptz-deck-touch\flash.done
