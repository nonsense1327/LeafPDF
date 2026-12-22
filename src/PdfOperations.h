#pragma once
#include <string>
#include <vector>
namespace PdfOperations {
bool WritePageSelection(const std::wstring&,const std::wstring&,const std::vector<int>&,std::wstring&);
bool RotatePage(const std::wstring&,const std::wstring&,int,int,std::wstring&);
bool MergeFiles(const std::vector<std::wstring>&,const std::wstring&,std::wstring&);
}
