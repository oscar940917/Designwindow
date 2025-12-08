# Designwindow

一個使用 Qt 框架開發的現代化設計視窗應用程式，具有完整的選單系統、工具列和狀態列。

## 專案特色

- 🎨 現代化的使用者介面設計
- 📝 完整的文字編輯功能
- 🔧 豐富的選單和工具列
- ⌨️ 支援快捷鍵操作
- 🖥️ 跨平台支援 (Windows, Linux, macOS)

## 系統需求

### 必要套件

- **Qt 5.12 或更新版本**
  - Qt Core
  - Qt GUI
  - Qt Widgets
- **C++ 編譯器** (支援 C++17 標準)
  - Windows: MSVC 2017+ 或 MinGW 8.0+
  - Linux: GCC 7.0+ 或 Clang 5.0+
  - macOS: Xcode 10.0+ (Clang)
- **CMake 3.10+** 或 **qmake** (Qt 建置工具)

## 安裝與建置

### Windows

#### 使用 Qt Creator (建議)
1. 下載並安裝 [Qt](https://www.qt.io/download)
2. 開啟 Qt Creator
3. 開啟專案檔案 `Designwindow.pro`
4. 選擇建置套件 (Kit)
5. 點擊 "建置" (Build) 按鈕
6. 點擊 "執行" (Run) 按鈕

#### 使用命令列
```bash
# 設定環境變數 (根據你的 Qt 安裝路徑調整)
set PATH=C:\Qt\5.15.2\mingw81_64\bin;%PATH%

# 產生 Makefile
qmake Designwindow.pro

# 編譯專案
mingw32-make
# 或使用 MSVC
nmake

# 執行程式
debug\Designwindow.exe
# 或
release\Designwindow.exe
```

### Linux (Ubuntu/Debian)

```bash
# 安裝 Qt 5 開發套件
sudo apt-get update
sudo apt-get install qt5-default qtbase5-dev qtbase5-dev-tools build-essential

# 或安裝特定版本的 Qt (推薦 Qt 5.15+)
sudo apt-get install qtbase5-dev qtbase5-dev-tools build-essential

# 產生 Makefile
qmake Designwindow.pro

# 編譯專案
make

# 執行程式
./Designwindow
```

### macOS

```bash
# 使用 Homebrew 安裝 Qt
brew install qt@5

# 將 Qt 加入 PATH
export PATH="/usr/local/opt/qt@5/bin:$PATH"

# 產生 Makefile
qmake Designwindow.pro

# 編譯專案
make

# 執行程式
open Designwindow.app
# 或
./Designwindow.app/Contents/MacOS/Designwindow
```

## 使用說明

### 基本操作

#### 檔案操作
- **新增檔案**: `Ctrl+N` 或選單 檔案 → 新增
- **開啟檔案**: `Ctrl+O` 或選單 檔案 → 開啟
- **儲存檔案**: `Ctrl+S` 或選單 檔案 → 儲存
- **另存新檔**: `Ctrl+Shift+S` 或選單 檔案 → 另存新檔
- **列印**: `Ctrl+P` 或選單 檔案 → 列印
- **結束程式**: `Alt+F4` 或選單 檔案 → 結束

#### 編輯操作
- **復原**: `Ctrl+Z` 或選單 編輯 → 復原
- **取消復原**: `Ctrl+Y` 或選單 編輯 → 取消復原
- **剪下**: `Ctrl+X` 或選單 編輯 → 剪下
- **複製**: `Ctrl+C` 或選單 編輯 → 複製
- **貼上**: `Ctrl+V` 或選單 編輯 → 貼上
- **刪除**: `Del` 或選單 編輯 → 刪除
- **全選**: `Ctrl+A` 或選單 編輯 → 全選

#### 檢視操作
- **放大**: `Ctrl++` 或選單 檢視 → 放大
- **縮小**: `Ctrl+-` 或選單 檢視 → 縮小
- **重設縮放**: `Ctrl+0` 或選單 檢視 → 重設縮放
- **全螢幕**: `F11` 或選單 檢視 → 全螢幕

#### 格式操作
- **字型設定**: 選單 格式 → 字型
- **段落設定**: 選單 格式 → 段落

#### 工具
- **設定**: 選單 工具 → 設定
- **自訂工具列**: 選單 工具 → 自訂

#### 說明
- **開啟說明**: `F1` 或選單 說明 → 說明主題
- **關於**: 選單 說明 → 關於

## 專案結構

```
Designwindow/
├── main.cpp              # 程式進入點
├── mainwindow.h          # 主視窗標頭檔
├── mainwindow.cpp        # 主視窗實作檔
├── mainwindow.ui         # Qt Designer UI 檔案
├── Designwindow.pro      # Qt 專案檔
├── README.md             # 專案說明文件
└── .gitignore            # Git 忽略檔案清單
```

## 開發

### 開啟 Qt Designer 編輯 UI

```bash
# Windows
designer mainwindow.ui

# Linux/macOS
designer mainwindow.ui
# 或
/path/to/Qt/5.x.x/gcc_64/bin/designer mainwindow.ui
```

### 新增功能

1. 在 `mainwindow.h` 中宣告新的槽函式 (slot)
2. 在 `mainwindow.cpp` 中實作槽函式
3. 在 `mainwindow.ui` 中使用 Qt Designer 連接訊號與槽
4. 重新編譯專案

## 常見問題

### Q: 為什麼無法執行編譯後的程式？

**A:** 請確認以下事項：
- 在 Windows 上執行 `.exe` 檔案需要 Windows 作業系統
- 在 Linux 上需要編譯成 Linux 可執行檔
- 在 macOS 上需要編譯成 macOS 可執行檔
- 確保 Qt 的動態函式庫 (DLL/SO) 在系統路徑中

### Q: 如何在沒有 Qt Creator 的情況下建置專案？

**A:** 請參考上方的命令列建置說明，確保已安裝 Qt 開發套件並正確設定環境變數。

### Q: 編譯時出現 "qmake: command not found" 錯誤

**A:** 請確認：
1. Qt 已正確安裝
2. Qt 的 `bin` 目錄已加入系統 PATH 環境變數
3. 使用正確的終端機/命令提示字元 (在 Windows 上可能需要使用 Qt 提供的命令提示字元)

## 授權

本專案採用 [MIT 授權條款](LICENSE)。

## 貢獻

歡迎提交 Issue 或 Pull Request！

## 聯絡方式

如有任何問題或建議，請透過 GitHub Issues 與我們聯絡。