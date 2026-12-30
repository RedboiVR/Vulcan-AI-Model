@echo off
type t_ban.txt
echo.
echo                    BUILD SYSTEM
echo --------------------------------------------------
echo Building Vulcan...

gcc -std=c17 -Wall -Wextra -pedantic src/VulcanMain.c src/Vulcan.c VulcanTransformerArchitecture/VTA_Conf.c VulcanTransformerArchitecture/VTA_Tensor.c -o Vulcan.exe

if errorlevel 1 (
    echo.
    echo Build Failed.
    pause
    exit /b 1
)

echo.
echo Build Successful.
pause