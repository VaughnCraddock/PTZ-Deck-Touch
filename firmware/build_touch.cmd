@echo off
rem build_touch.cmd - normalize timestamps (future mtimes make
rem ninja loop CMake forever - the stage-1 lesson), then build.
cd /d C:\dev\ptz-deck-touch
C:\Users\VaughnCraddock\.platformio\penv\Scripts\python.exe -c "import os,time; [os.utime(os.path.join(r,f), (time.time(), time.time())) for r,d,fs in os.walk('.') if '.pio' not in r for f in fs]"
C:\Users\VaughnCraddock\.platformio\penv\Scripts\pio.exe run -e ptz-deck-touch > build.log 2>&1
echo DONE > build.done
