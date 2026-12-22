#include "App.h"
#include <windows.h>
int WINAPI wWinMain(HINSTANCE instance,HINSTANCE,PWSTR,int show){App app;if(!app.Create(instance))return 1;ShowWindow(app.Window(),show);UpdateWindow(app.Window());MSG msg{};while(GetMessageW(&msg,nullptr,0,0)>0){TranslateMessage(&msg);DispatchMessageW(&msg);}return (int)msg.wParam;}
