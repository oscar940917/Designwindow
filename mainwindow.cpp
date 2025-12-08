#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QTextEdit>
#include <QFileDialog>
#include <QMessageBox>
#include <QFontDialog>
#include <QTextDocumentWriter>
#include <QPrinter>
#include <QPrintDialog>
#include <QFile>
#include <QTextStream>
#include <QCloseEvent>
#include <QFileInfo>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , currentFileName("")
    , isModified(false)
    , currentZoomFactor(1.0)
    , originalFontSize(11)
{
    ui->setupUi(this);
    setupTextEditor();
    connectActions();
    updateWindowTitle();
    
    // Set status bar message
    ui->statusBar->showMessage(tr("就緒"), 3000);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setupTextEditor()
{
    // Create text editor as central widget
    textEdit = new QTextEdit(this);
    textEdit->setStyleSheet(
        "QTextEdit {"
        "   border: none;"
        "   font-family: 'Consolas', 'Microsoft JhengHei', monospace;"
        "   font-size: 11pt;"
        "   padding: 10px;"
        "}"
    );
    
    // Replace the central widget with text editor
    delete ui->centralwidget;
    setCentralWidget(textEdit);
    
    // Connect document modification signal
    connect(textEdit->document(), &QTextDocument::modificationChanged,
            this, &MainWindow::onDocumentModified);
}

void MainWindow::connectActions()
{
    // File menu connections
    connect(ui->actionNew, &QAction::triggered, this, &MainWindow::onNewFile);
    connect(ui->actionOpen, &QAction::triggered, this, &MainWindow::onOpenFile);
    connect(ui->actionSave, &QAction::triggered, this, &MainWindow::onSaveFile);
    connect(ui->actionSaveAs, &QAction::triggered, this, &MainWindow::onSaveAsFile);
    connect(ui->actionPrint, &QAction::triggered, this, &MainWindow::onPrint);
    
    // Edit menu connections
    connect(ui->actionUndo, &QAction::triggered, this, &MainWindow::onUndo);
    connect(ui->actionRedo, &QAction::triggered, this, &MainWindow::onRedo);
    connect(ui->actionCut, &QAction::triggered, this, &MainWindow::onCut);
    connect(ui->actionCopy, &QAction::triggered, this, &MainWindow::onCopy);
    connect(ui->actionPaste, &QAction::triggered, this, &MainWindow::onPaste);
    connect(ui->actionDelete, &QAction::triggered, this, &MainWindow::onDelete);
    connect(ui->actionSelectAll, &QAction::triggered, this, &MainWindow::onSelectAll);
    
    // View menu connections
    connect(ui->actionZoomIn, &QAction::triggered, this, &MainWindow::onZoomIn);
    connect(ui->actionZoomOut, &QAction::triggered, this, &MainWindow::onZoomOut);
    connect(ui->actionResetZoom, &QAction::triggered, this, &MainWindow::onResetZoom);
    connect(ui->actionFullScreen, &QAction::triggered, this, &MainWindow::onFullScreen);
    
    // Format menu connections
    connect(ui->actionFont, &QAction::triggered, this, &MainWindow::onFont);
    connect(ui->actionParagraph, &QAction::triggered, this, &MainWindow::onParagraph);
    
    // Tools menu connections
    connect(ui->actionSettings, &QAction::triggered, this, &MainWindow::onSettings);
    connect(ui->actionCustomize, &QAction::triggered, this, &MainWindow::onCustomize);
    
    // Help menu connections
    connect(ui->actionHelp, &QAction::triggered, this, &MainWindow::onHelp);
    connect(ui->actionAbout, &QAction::triggered, this, &MainWindow::onAbout);
    
    // Connect text edit actions to enable/disable based on content
    connect(textEdit, &QTextEdit::copyAvailable, ui->actionCut, &QAction::setEnabled);
    connect(textEdit, &QTextEdit::copyAvailable, ui->actionCopy, &QAction::setEnabled);
    connect(textEdit, &QTextEdit::undoAvailable, ui->actionUndo, &QAction::setEnabled);
    connect(textEdit, &QTextEdit::redoAvailable, ui->actionRedo, &QAction::setEnabled);
    
    // Initially disable some actions
    ui->actionCut->setEnabled(false);
    ui->actionCopy->setEnabled(false);
    ui->actionUndo->setEnabled(false);
    ui->actionRedo->setEnabled(false);
}

// File menu slots
void MainWindow::onNewFile()
{
    if (maybeSave()) {
        textEdit->clear();
        setCurrentFileName("");
        ui->statusBar->showMessage(tr("已建立新檔案"), 2000);
    }
}

void MainWindow::onOpenFile()
{
    if (maybeSave()) {
        QString fileName = QFileDialog::getOpenFileName(this,
            tr("開啟檔案"), "",
            tr("文字檔案 (*.txt);;所有檔案 (*)"));
        
        if (!fileName.isEmpty()) {
            QFile file(fileName);
            if (file.open(QFile::ReadOnly | QFile::Text)) {
                QTextStream in(&file);
                textEdit->setPlainText(in.readAll());
                file.close();
                setCurrentFileName(fileName);
                ui->statusBar->showMessage(tr("已開啟檔案: %1").arg(fileName), 2000);
            } else {
                QMessageBox::warning(this, tr("錯誤"),
                    tr("無法開啟檔案: %1").arg(file.errorString()));
            }
        }
    }
}

void MainWindow::onSaveFile()
{
    if (currentFileName.isEmpty()) {
        onSaveAsFile();
    } else {
        QFile file(currentFileName);
        if (file.open(QFile::WriteOnly | QFile::Text)) {
            QTextStream out(&file);
            out << textEdit->toPlainText();
            file.close();
            textEdit->document()->setModified(false);
            ui->statusBar->showMessage(tr("已儲存檔案: %1").arg(currentFileName), 2000);
        } else {
            QMessageBox::warning(this, tr("錯誤"),
                tr("無法儲存檔案: %1").arg(file.errorString()));
        }
    }
}

void MainWindow::onSaveAsFile()
{
    QString fileName = QFileDialog::getSaveFileName(this,
        tr("另存新檔"), "",
        tr("文字檔案 (*.txt);;所有檔案 (*)"));
    
    if (!fileName.isEmpty()) {
        QFile file(fileName);
        if (file.open(QFile::WriteOnly | QFile::Text)) {
            QTextStream out(&file);
            out << textEdit->toPlainText();
            file.close();
            setCurrentFileName(fileName);
            textEdit->document()->setModified(false);
            ui->statusBar->showMessage(tr("已另存檔案: %1").arg(fileName), 2000);
        } else {
            QMessageBox::warning(this, tr("錯誤"),
                tr("無法儲存檔案: %1").arg(file.errorString()));
        }
    }
}

void MainWindow::onPrint()
{
#ifndef QT_NO_PRINTER
    QPrinter printer(QPrinter::HighResolution);
    QPrintDialog dialog(&printer, this);
    dialog.setWindowTitle(tr("列印文件"));
    
    if (dialog.exec() == QDialog::Accepted) {
        textEdit->print(&printer);
        ui->statusBar->showMessage(tr("已傳送列印工作"), 2000);
    }
#else
    QMessageBox::information(this, tr("資訊"),
        tr("此版本不支援列印功能"));
#endif
}

// Edit menu slots
void MainWindow::onUndo()
{
    textEdit->undo();
    ui->statusBar->showMessage(tr("已復原"), 2000);
}

void MainWindow::onRedo()
{
    textEdit->redo();
    ui->statusBar->showMessage(tr("已取消復原"), 2000);
}

void MainWindow::onCut()
{
    textEdit->cut();
    ui->statusBar->showMessage(tr("已剪下"), 2000);
}

void MainWindow::onCopy()
{
    textEdit->copy();
    ui->statusBar->showMessage(tr("已複製"), 2000);
}

void MainWindow::onPaste()
{
    textEdit->paste();
    ui->statusBar->showMessage(tr("已貼上"), 2000);
}

void MainWindow::onDelete()
{
    textEdit->textCursor().removeSelectedText();
    ui->statusBar->showMessage(tr("已刪除"), 2000);
}

void MainWindow::onSelectAll()
{
    textEdit->selectAll();
    ui->statusBar->showMessage(tr("已全選"), 2000);
}

// View menu slots
void MainWindow::onZoomIn()
{
    if (currentZoomFactor < 3.0) {
        currentZoomFactor += 0.1;
        QFont font = textEdit->font();
        font.setPointSize(qRound(originalFontSize * currentZoomFactor));
        textEdit->setFont(font);
        ui->statusBar->showMessage(tr("縮放: %1%").arg(int(currentZoomFactor * 100)), 2000);
    }
}

void MainWindow::onZoomOut()
{
    if (currentZoomFactor > 0.5) {
        currentZoomFactor -= 0.1;
        QFont font = textEdit->font();
        font.setPointSize(qRound(originalFontSize * currentZoomFactor));
        textEdit->setFont(font);
        ui->statusBar->showMessage(tr("縮放: %1%").arg(int(currentZoomFactor * 100)), 2000);
    }
}

void MainWindow::onResetZoom()
{
    currentZoomFactor = 1.0;
    QFont font = textEdit->font();
    font.setPointSize(originalFontSize);
    textEdit->setFont(font);
    ui->statusBar->showMessage(tr("縮放: 100%"), 2000);
}

void MainWindow::onFullScreen()
{
    if (isFullScreen()) {
        showNormal();
        ui->statusBar->showMessage(tr("已退出全螢幕"), 2000);
    } else {
        showFullScreen();
        ui->statusBar->showMessage(tr("已進入全螢幕 (按 F11 退出)"), 3000);
    }
}

// Format menu slots
void MainWindow::onFont()
{
    bool ok;
    QFont font = QFontDialog::getFont(&ok, textEdit->font(), this, tr("選擇字型"));
    if (ok) {
        textEdit->setFont(font);
        originalFontSize = font.pointSize();
        currentZoomFactor = 1.0;
        ui->statusBar->showMessage(tr("已變更字型"), 2000);
    }
}

void MainWindow::onParagraph()
{
    QMessageBox::information(this, tr("段落設定"),
        tr("段落設定功能尚未實作。\n\n您可以使用以下快捷鍵：\n"
           "• Ctrl+L: 靠左對齊\n"
           "• Ctrl+E: 置中對齊\n"
           "• Ctrl+R: 靠右對齊\n"
           "• Ctrl+J: 左右對齊"));
}

// Tools menu slots
void MainWindow::onSettings()
{
    QMessageBox::information(this, tr("設定"),
        tr("設定對話框尚未實作。\n\n預設設定已套用。"));
}

void MainWindow::onCustomize()
{
    QMessageBox::information(this, tr("自訂"),
        tr("自訂功能尚未實作。\n\n您可以拖曳工具列來調整位置。"));
}

// Help menu slots
void MainWindow::onHelp()
{
    QMessageBox::information(this, tr("說明"),
        tr("Design Window v1.0\n\n"
           "這是一個使用 Qt 開發的文字編輯器。\n\n"
           "基本操作：\n"
           "• Ctrl+N: 新增檔案\n"
           "• Ctrl+O: 開啟檔案\n"
           "• Ctrl+S: 儲存檔案\n"
           "• Ctrl+Z: 復原\n"
           "• Ctrl+Y: 取消復原\n"
           "• Ctrl+X: 剪下\n"
           "• Ctrl+C: 複製\n"
           "• Ctrl+V: 貼上\n"
           "• F11: 全螢幕\n\n"
           "更多資訊請參閱 README.md"));
}

void MainWindow::onAbout()
{
    QMessageBox::about(this, tr("關於"),
        tr("<h2>Design Window</h2>"
           "<p>版本 1.0</p>"
           "<p>一個現代化的文字編輯器</p>"
           "<p>使用 Qt %1 開發</p>"
           "<p>Copyright © 2025</p>").arg(QT_VERSION_STR));
}

// Document modification tracking
void MainWindow::onDocumentModified()
{
    isModified = textEdit->document()->isModified();
    updateWindowTitle();
}

// Helper functions
bool MainWindow::maybeSave()
{
    if (!textEdit->document()->isModified())
        return true;
    
    QMessageBox::StandardButton ret;
    ret = QMessageBox::warning(this, tr("未儲存的變更"),
        tr("文件已被修改。\n是否要儲存變更？"),
        QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
    
    if (ret == QMessageBox::Save) {
        onSaveFile();
        return true;
    } else if (ret == QMessageBox::Cancel) {
        return false;
    }
    return true;
}

void MainWindow::setCurrentFileName(const QString &fileName)
{
    currentFileName = fileName;
    textEdit->document()->setModified(false);
    updateWindowTitle();
}

void MainWindow::updateWindowTitle()
{
    QString shownName = currentFileName;
    if (currentFileName.isEmpty())
        shownName = "未命名";
    else
        shownName = QFileInfo(currentFileName).fileName();
    
    if (isModified)
        shownName += " *";
    
    setWindowTitle(tr("%1 - Design Window").arg(shownName));
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (maybeSave()) {
        event->accept();
    } else {
        event->ignore();
    }
}
