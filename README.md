# LeafPDF — Visual Studio 2022 build package (x64)

本版目標：以 Windows 10/11 x64、Visual Studio 2022、MSVC 與 CMake 建置原生 Win32 PDF 編輯器。

## 第一次準備
1. 安裝 **Visual Studio 2022**，勾選「使用 C++ 的桌面開發」與 CMake 工具。
2. 安裝 **Git for Windows**。
3. 確認電腦可連線到 GitHub 與 NuGet。
4. 雙擊 `Open-LeafPDF-VS2022.bat`。

腳本會自動：
- 下載並 bootstrap Microsoft vcpkg
- 透過 `vcpkg.json` 安裝 qpdf 及其相依套件（x64-windows-static-md）
- 從 NuGet 取得 PDFium 原生 x64 headers、import library 與 DLL
- 將 PDFium 整理到 `third_party/pdfium`

## 之後編譯
在 Visual Studio 2022 開啟本資料夾（File → Open → Folder），選擇 CMake 設定 `vs2022-x64-release`，再執行 Build → Build All。產物預期位於 `build\\Release\\LeafPDF.exe`。

也可在 VS 的 CMake 組態下選擇 `release` build preset。命令列建置可執行 `scripts\build-windows.ps1`。

## 重要限制／誠實說明
- 此 ZIP 不包含第三方二進位套件；首次執行腳本時會從 GitHub、NuGet 下載並安裝。因目前執行環境無法連外下載，也沒有 Windows/MSVC，無法把真實 PDFium/qpdf 二進位檔直接塞入 ZIP 或在此驗證 EXE。
- 需網路連線及 Git for Windows；不是完全離線安裝包。
- 請使用 x64 Release。qpdf 的 MSVC 預編譯外部依賴通常不適用 Debug 組態；本專案透過 vcpkg 以目前 MSVC 環境建置 qpdf。
- 目前功能仍屬開發版本。頁面排序/刪除/旋轉工作副本狀態、錯誤處理與 PDF 相容性仍需實機測試；請勿只用重要原件測試。


## Phase 6 修正
- 修正 UTF-8 路徑轉換的輸出緩衝區大小。
- 使用 qpdf 公開的 `QPDFPageDocumentHelper::addPage` 進行跨文件頁面複製，不再呼叫不存在的 `addPageContents` / `replacePages`。
- 修正預覽使用頁面排序映射，並阻止刪除全部頁面後輸出空 PDF。
- 合併時保留來源文件物件直到輸出完成，以符合 qpdf 跨文件複製頁面的生命週期要求。

這些是程式碼層面的修正，尚未在本環境的 Windows/MSVC 上實際編譯；請以實際 VS2022 編譯結果為準。


## Phase 7：雲端 Windows 編譯工作流程
新增 `.github/workflows/windows-build.yml`。把專案上傳到自己的 GitHub repository 後，GitHub Actions 會在 Windows Server 2022 + MSVC x64 runner 上執行相依安裝、CMake configure/build，並將 `LeafPDF-Windows-x64` 作為 Actions artifact。也可在 GitHub 的 Actions 頁面手動執行 `Build LeafPDF for Windows x64`。

注意：這個工作流程提供真正的 Windows 編譯器，但此對話環境沒有權限替你推送到你的 GitHub repository 或啟動你的 Actions 執行。因此此 ZIP 本身仍不是已編譯 EXE；要取得 EXE，需先將專案放到 GitHub 執行 workflow，並下載成功執行後的 artifact。


## Phase 8：編譯與穩定性修正
- 修正 qpdf 錯誤訊息 UTF-8 轉寬字串時的緩衝區越界寫入。
- qpdf 輸入／輸出路徑轉換失敗時，改為明確回報錯誤。
- PDFium 預覽加入空白尺寸與 bitmap 建立失敗檢查，避免視窗尺寸極小時產生無效 bitmap。
- 旋轉頁面前先關閉 PDFium 文件，避免 Windows 檔案鎖定妨礙 qpdf 建立工作副本；失敗時重新開啟原文件。
- 另存新檔時阻止直接覆寫目前開啟的來源 PDF。
- 修正 `build-windows.ps1` 使用錯誤 preset 的問題，統一使用 `vs2022-x64-release`。
- 增加 qpdf CMake target 名稱相容判斷、MSVC UTF-8 原始碼編譯選項，並只選用 NuGet 穩定版 PDFium。

## 尚未完成的驗證
本次執行環境仍是 Linux，沒有 Windows SDK、MSVC、MinGW-w64 或 Wine；因此無法在這裡完成 Windows 編譯或執行測試。Phase 8 是針對程式碼與建置流程的修正版本，不代表已經成功產生或驗證 `LeafPDF.exe`。請以 GitHub Actions 的 Windows x64 建置結果作為下一個驗證關卡。
