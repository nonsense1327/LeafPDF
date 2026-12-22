#pragma once
#include <windows.h>
#include <string>
#include <fpdfview.h>
class PdfiumDocument {
public: PdfiumDocument(); ~PdfiumDocument(); bool Open(const std::wstring&); void Close(); int PageCount() const; bool RenderPage(int,HDC,const RECT&);
private: FPDF_DOCUMENT doc_{};
};
