# 貢獻指南 (Contributing Guide)

感謝您對 Designwindow 專案感興趣！我們歡迎各種形式的貢獻。

## 如何貢獻

### 回報問題 (Reporting Issues)

如果您發現錯誤或有功能建議：

1. 檢查 [Issues](https://github.com/oscar940917/Designwindow/issues) 確認問題是否已被回報
2. 如果沒有，建立新的 Issue
3. 提供詳細的問題描述，包括：
   - 作業系統和版本
   - Qt 版本
   - 重現步驟
   - 預期行為和實際行為
   - 錯誤訊息或截圖（如果適用）

### 提交程式碼 (Submitting Code)

1. Fork 此專案
2. 建立您的功能分支 (`git checkout -b feature/AmazingFeature`)
3. 提交您的變更 (`git commit -m 'Add some AmazingFeature'`)
4. 推送到分支 (`git push origin feature/AmazingFeature`)
5. 開啟 Pull Request

### 程式碼規範

- 遵循現有的程式碼風格
- 使用有意義的變數和函式名稱
- 為複雜的邏輯添加註解
- 保持函式簡短和專注
- 遵循 C++ 最佳實踐

### 提交訊息規範

提交訊息應該清楚描述變更內容：

```
Add feature: 簡短描述

詳細說明變更內容和原因（如果需要）
```

### 測試

在提交 Pull Request 之前，請確保：

- 程式碼可以在不同平台上成功編譯（Linux、Windows、macOS）
- 所有功能正常運作
- 沒有產生新的警告或錯誤

## 開發環境設定

### 必要工具

- Qt 5.12+ 開發環境
- C++17 相容的編譯器
- Git

### 設定步驟

1. Clone 專案：
   ```bash
   git clone https://github.com/oscar940917/Designwindow.git
   cd Designwindow
   ```

2. 開啟 Qt Creator 並載入 `Designwindow.pro`

3. 設定建置套件

4. 開始開發！

## 專案結構

```
Designwindow/
├── .github/           # GitHub 設定和工作流程
├── main.cpp           # 程式進入點
├── mainwindow.h       # 主視窗標頭檔
├── mainwindow.cpp     # 主視窗實作
├── mainwindow.ui      # UI 設計檔案
├── Designwindow.pro   # Qt 專案檔
├── README.md          # 專案說明
├── CONTRIBUTING.md    # 本文件
└── LICENSE            # 授權條款
```

## 需要幫助？

如果您在貢獻過程中遇到問題：

1. 查看 [README.md](README.md) 瞭解專案基本資訊
2. 瀏覽現有的 [Issues](https://github.com/oscar940917/Designwindow/issues)
3. 在 Issue 中提問

## 行為準則

參與此專案時，請：

- 尊重所有貢獻者
- 接受建設性批評
- 專注於對社群最有利的事情
- 保持友善和專業

## 授權

提交貢獻即表示您同意您的貢獻將採用與專案相同的 [MIT License](LICENSE) 授權。
