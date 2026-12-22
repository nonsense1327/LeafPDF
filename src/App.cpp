#include "App.h"
#include "PdfOperations.h"
#include <commdlg.h>
#include <algorithm>
#include <filesystem>
namespace {
enum{ID_OPEN=1001,ID_DELETE,ID_ROTATE,ID_UP,ID_DOWN,ID_MERGE,ID_SAVE,ID_LIST};
std::wstring Pick(HWND h,bool save){wchar_t p[32768]{};OPENFILENAMEW o{sizeof(o)};o.hwndOwner=h;o.lpstrFile=p;o.nMaxFile=32768;o.lpstrFilter=L"PDF files (*.pdf)\\0*.pdf\\0All files (*.*)\\0*.*\\0";o.nFilterIndex=1;o.Flags=OFN_PATHMUSTEXIST|OFN_NOCHANGEDIR|(save?OFN_OVERWRITEPROMPT:OFN_FILEMUSTEXIST);return (save?GetSaveFileNameW(&o):GetOpenFileNameW(&o))?p:L"";}
}
bool App::Create(HINSTANCE i){instance_=i;WNDCLASSW c{};c.lpfnWndProc=WndProc;c.hInstance=i;c.lpszClassName=L"LeafPDFWindow";c.hCursor=LoadCursor(nullptr,IDC_ARROW);c.hbrBackground=(HBRUSH)(COLOR_WINDOW+1);RegisterClassW(&c);hwnd_=CreateWindowW(c.lpszClassName,L"LeafPDF - PDF Editor",WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,1120,760,nullptr,nullptr,i,this);return hwnd_!=nullptr;}
LRESULT CALLBACK App::WndProc(HWND h,UINT m,WPARAM w,LPARAM l){App* s=(App*)GetWindowLongPtrW(h,GWLP_USERDATA);if(m==WM_NCCREATE){s=(App*)((CREATESTRUCTW*)l)->lpCreateParams;SetWindowLongPtrW(h,GWLP_USERDATA,(LONG_PTR)s);}return s?s->Handle(m,w,l):DefWindowProcW(h,m,w,l);}
LRESULT App::Handle(UINT m,WPARAM w,LPARAM l){switch(m){case WM_CREATE:
CreateWindowW(L"BUTTON",L"開啟",WS_CHILD|WS_VISIBLE,12,12,70,30,hwnd_,(HMENU)ID_OPEN,instance_,nullptr);
CreateWindowW(L"BUTTON",L"刪除頁",WS_CHILD|WS_VISIBLE,88,12,75,30,hwnd_,(HMENU)ID_DELETE,instance_,nullptr);
CreateWindowW(L"BUTTON",L"旋轉 90°",WS_CHILD|WS_VISIBLE,169,12,85,30,hwnd_,(HMENU)ID_ROTATE,instance_,nullptr);
CreateWindowW(L"BUTTON",L"上移",WS_CHILD|WS_VISIBLE,260,12,60,30,hwnd_,(HMENU)ID_UP,instance_,nullptr);
CreateWindowW(L"BUTTON",L"下移",WS_CHILD|WS_VISIBLE,326,12,60,30,hwnd_,(HMENU)ID_DOWN,instance_,nullptr);
CreateWindowW(L"BUTTON",L"合併 PDF",WS_CHILD|WS_VISIBLE,392,12,85,30,hwnd_,(HMENU)ID_MERGE,instance_,nullptr);
CreateWindowW(L"BUTTON",L"另存新檔",WS_CHILD|WS_VISIBLE,483,12,90,30,hwnd_,(HMENU)ID_SAVE,instance_,nullptr);
list_=CreateWindowW(L"LISTBOX",L"",WS_CHILD|WS_VISIBLE|WS_BORDER|LBS_NOTIFY|WS_VSCROLL,12,54,220,620,hwnd_,(HMENU)ID_LIST,instance_,nullptr);
preview_=CreateWindowW(L"STATIC",L"開啟 PDF 以預覽",WS_CHILD|WS_VISIBLE|SS_OWNERDRAW,244,54,840,620,hwnd_,nullptr,instance_,nullptr);
status_=CreateWindowW(L"STATIC",L"就緒",WS_CHILD|WS_VISIBLE,12,684,1060,24,hwnd_,nullptr,instance_,nullptr);return 0;
case WM_SIZE:{int x=LOWORD(l),y=HIWORD(l);if(list_){MoveWindow(list_,12,54,220,y-100,TRUE);MoveWindow(preview_,244,54,x-270,y-100,TRUE);MoveWindow(status_,12,y-34,x-24,24,TRUE);}return 0;}
case WM_COMMAND:switch(LOWORD(w)){case ID_OPEN:OpenPdf();break;case ID_DELETE:RemoveSelectedPage();break;case ID_ROTATE:RotateSelectedPage();break;case ID_UP:MoveSelectedPage(-1);break;case ID_DOWN:MoveSelectedPage(1);break;case ID_MERGE:MergePdf();break;case ID_SAVE:SaveAs();break;case ID_LIST:if(HIWORD(w)==LBN_SELCHANGE){currentPage_=(int)SendMessageW(list_,LB_GETCURSEL,0,0);InvalidateRect(preview_,nullptr,TRUE);}break;}return 0;
case WM_DRAWITEM:{auto d=(DRAWITEMSTRUCT*)l;if(d->hwndItem==preview_){FillRect(d->hDC,&d->rcItem,(HBRUSH)GetStockObject(WHITE_BRUSH));if(!pageOrder_.empty()&&currentPage_>=0&&currentPage_<(int)pageOrder_.size())document_.RenderPage(pageOrder_[(size_t)currentPage_],d->hDC,d->rcItem);return TRUE;}break;}
case WM_DESTROY:PostQuitMessage(0);return 0;}return DefWindowProcW(hwnd_,m,w,l);}
void App::SetStatus(const std::wstring& s){SetWindowTextW(status_,s.c_str());}
void App::OpenPdf(){auto p=Pick(hwnd_,false);if(p.empty())return;if(!document_.Open(p)){MessageBoxW(hwnd_,L"無法開啟 PDF",L"LeafPDF",MB_ICONERROR);return;}currentPath_=p;pageOrder_.clear();for(int i=0;i<document_.PageCount();++i)pageOrder_.push_back(i);currentPage_=0;RefreshPages();SetStatus(L"已開啟 "+p);}
void App::RefreshPages(){SendMessageW(list_,LB_RESETCONTENT,0,0);for(size_t i=0;i<pageOrder_.size();++i){auto s=L"第 "+std::to_wstring(i+1)+L" 頁";SendMessageW(list_,LB_ADDSTRING,0,(LPARAM)s.c_str());}if(!pageOrder_.empty())SendMessageW(list_,LB_SETCURSEL,currentPage_,0);else currentPage_=0;InvalidateRect(preview_,nullptr,TRUE);}
void App::RemoveSelectedPage(){int i=(int)SendMessageW(list_,LB_GETCURSEL,0,0);if(i<0)return;pageOrder_.erase(pageOrder_.begin()+i);currentPage_=pageOrder_.empty()?0:std::min(i,(int)pageOrder_.size()-1);RefreshPages();SetStatus(L"已標記刪除；請另存新檔");}
void App::RotateSelectedPage(){int i=(int)SendMessageW(list_,LB_GETCURSEL,0,0);if(i<0)return;auto src=currentPath_,out=src+L".leafpdf-tmp.pdf";std::wstring e;document_.Close();if(!PdfOperations::RotatePage(src,out,pageOrder_[(size_t)i],90,e)){document_.Open(src);MessageBoxW(hwnd_,e.c_str(),L"旋轉失敗",MB_ICONERROR);return;}if(!document_.Open(out)){document_.Open(src);MessageBoxW(hwnd_,L"無法重新開啟暫存 PDF",L"LeafPDF",MB_ICONERROR);return;}currentPath_=out;RefreshPages();SetStatus(L"已旋轉頁面");}
void App::MoveSelectedPage(int d){int i=(int)SendMessageW(list_,LB_GETCURSEL,0,0),j=i+d;if(i<0||j<0||j>=(int)pageOrder_.size())return;std::swap(pageOrder_[(size_t)i],pageOrder_[(size_t)j]);currentPage_=j;RefreshPages();}
void App::MergePdf(){std::vector<std::wstring> f;auto a=Pick(hwnd_,false);if(a.empty())return;f.push_back(a);auto b=Pick(hwnd_,false);if(b.empty())return;f.push_back(b);auto o=Pick(hwnd_,true);if(o.empty())return;std::wstring e;if(!PdfOperations::MergeFiles(f,o,e))MessageBoxW(hwnd_,e.c_str(),L"合併失敗",MB_ICONERROR);else SetStatus(L"合併完成");}
void App::SaveAs(){if(currentPath_.empty()||pageOrder_.empty())return;auto o=Pick(hwnd_,true);if(o.empty())return;if(std::filesystem::path(o).lexically_normal()==std::filesystem::path(currentPath_).lexically_normal()){MessageBoxW(hwnd_,L"請勿覆寫來源檔案",L"LeafPDF",MB_ICONWARNING);return;}std::wstring e;if(!PdfOperations::WritePageSelection(currentPath_,o,pageOrder_,e))MessageBoxW(hwnd_,e.c_str(),L"儲存失敗",MB_ICONERROR);else SetStatus(L"已儲存："+o);}
