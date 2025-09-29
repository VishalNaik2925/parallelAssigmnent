@echo off
echo Starting Parallel Prime Computer...

echo.
echo Installing frontend dependencies...
call npm install

echo.
echo Building backend for Windows...
cd backend
call make -f Makefile.windows build
if errorlevel 1 (
    echo Backend build failed. Make sure you have GCC with OpenMP support installed.
    echo You can still run the frontend with simulation mode.
    cd ..
    goto :frontend
)

echo.
echo Starting backend server...
start "Backend Server" cmd /k "make -f Makefile.windows run"

cd ..

:frontend
echo.
echo Starting React frontend...
echo The application will open in your browser at http://localhost:3000
call npm start

pause
