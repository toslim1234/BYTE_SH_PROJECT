@echo off
cd /d "D:\ANDROID_STUDIO\KERNEL_EXTERNAL\mentahan kernel"
echo [BUILD] Working dir: %CD%
D:\ANDROID-STUDIO_SDK\ndk\21.0.6113669\ndk-build.cmd -B
echo [BUILD] Exit code: %ERRORLEVEL%
