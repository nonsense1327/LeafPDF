#include "PdfiumDocument.h"
#include <algorithm>
PdfiumDocument::PdfiumDocument(){FPDF_InitLibrary();}
PdfiumDocument::~PdfiumDocument(){Close();FPDF_DestroyLibrary();}
static std::string Utf8(const std::wstring& s){if(s.empty())return {};int n=WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,s.c_str(),-1,nullptr,0,nullptr,nullptr);if(n<=1)return {};std::string r((size_t)n,'\\0');if(!WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,s.c_str(),-1,r.data(),n,nullptr,nullptr))return {};r.resize((size_t)n-1);return r;}
bool PdfiumDocument::Open(const std::wstring& p){Close();auto u=Utf8(p);if(u.empty())return false;doc_=FPDF_LoadDocument(u.c_str(),nullptr);return doc_!=nullptr;}
void PdfiumDocument::Close(){if(doc_){FPDF_CloseDocument(doc_);doc_=nullptr;}}
int PdfiumDocument::PageCount()const{return doc_?FPDF_GetPageCount(doc_):0;}
bool PdfiumDocument::RenderPage(int i,HDC dc,const RECT& r){if(!doc_||i<0||i>=PageCount())return false;auto p=FPDF_LoadPage(doc_,i);if(!p)return false;double pw=FPDF_GetPageWidth(p),ph=FPDF_GetPageHeight(p);int w=r.right-r.left,h=r.bottom-r.top;if(pw<=0||ph<=0||w<=0||h<=0){FPDF_ClosePage(p);return false;}double s=std::min((double)w/pw,(double)h/ph);int rw=(int)(pw*s),rh=(int)(ph*s),x=r.left+(w-rw)/2,y=r.top+(h-rh)/2;auto b=FPDFBitmap_Create(rw,rh,1);if(!b){FPDF_ClosePage(p);return false;}FPDFBitmap_FillRect(b,0,0,rw,rh,0xffffffff);FPDF_RenderPageBitmap(b,p,0,0,rw,rh,0,FPDF_ANNOT);BITMAPINFO bi{};bi.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);bi.bmiHeader.biWidth=rw;bi.bmiHeader.biHeight=-rh;bi.bmiHeader.biPlanes=1;bi.bmiHeader.biBitCount=32;bi.bmiHeader.biCompression=BI_RGB;StretchDIBits(dc,x,y,rw,rh,0,0,rw,rh,FPDFBitmap_GetBuffer(b),&bi,DIB_RGB_COLORS,SRCCOPY);FPDFBitmap_Destroy(b);FPDF_ClosePage(p);return true;}
