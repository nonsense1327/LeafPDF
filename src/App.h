#pragma once
#include <windows.h>
#include <string>
#include <vector>
#include "PdfiumDocument.h"
class App {
public: bool Create(HINSTANCE); HWND Window() const{return hwnd_;}
private:
 static LRESULT CALLBACK WndProc(HWND,UINT,WPARAM,LPARAM);
 LRESULT Handle(UINT,WPARAM,LPARAM);
 void OpenPdf(); void RefreshPages(); void RemoveSelectedPage(); void RotateSelectedPage(); void MoveSelectedPage(int); void MergePdf(); void SaveAs(); void SetStatus(const std::wstring&);
 HWND hwnd_{},list_{},preview_{},status_{}; HINSTANCE instance_{}; PdfiumDocument document_; std::wstring currentPath_; std::vector<int> pageOrder_; int currentPage_{};
};
