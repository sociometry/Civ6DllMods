@echo off
rem 通过解决方案编译，不要直接编 .vcxproj：
rem 项目里的 $(SolutionDir)include 只有在 MSBuild 处理 .sln 时才有定义，
rem 直接编项目会退化成相对路径，报 “无法打开包括文件: HookAPI.h”。
setlocal
set MSB="E:\VisualStudio\Products\MSBuild\Current\Bin\amd64\MSBuild.exe"
set SLN=%~dp0Recipes.sln
%MSB% %SLN% -t:Civ6BasePlugin_Global -p:Configuration=Release -p:Platform=x64 -m -v:minimal -nologo
exit /b %ERRORLEVEL%
