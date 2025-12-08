#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QFileDialog>
#include <QMessageBox>
#include <QTextStream>
#include <QFontDialog>
#include <QPrinter>
#include <QPrintDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("文字編輯器");
}

MainWindow::~MainWindow()
{
    delete ui;
}

//
// ===================== File =====================
//
void MainWindow::on_actionNew_triggered()
{
    ui->textEdit->clear();
    currentFilePath.clear();
    setWindowTitle("未命名 - 文字編輯器");
}

void MainWindow::on_actionOpen_triggered()
{
    QString path = QFileDialog::getOpenFileName(
        this, "開啟檔案", "", "文字檔 (*.txt);;所有檔案 (*.*)");

    if (path.isEmpty()) return;

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "錯誤", "無法開啟檔案");
        return;
    }

    QTextStream in(&file);
    ui->textEdit->setPlainText(in.readAll());
    file.close();

    currentFilePath = path;
    setWindowTitle(path + " - 文字編輯器");
}

void MainWindow::saveToFile(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "錯誤", "無法儲存檔案");
        return;
    }

    QTextStream out(&file);
    out << ui->textEdit->toPlainText();
    file.close();

    currentFilePath = path;
    setWindowTitle(path + " - 文字編輯器");
}

void MainWindow::on_actionSave_triggered()
{
    if (currentFilePath.isEmpty()) {
        on_actionSaveAs_triggered();
        return;
    }
    saveToFile(currentFilePath);
}

void MainWindow::on_actionSaveAs_triggered()
{
    QString path = QFileDialog::getSaveFileName(
        this, "另存新檔", "", "文字檔 (*.txt);;所有檔案 (*.*)");

    if (path.isEmpty()) return;

    saveToFile(path);
}

void MainWindow::on_actionPrint_triggered()
{
    QPrinter printer;
    QPrintDialog dialog(&printer, this);

    if (dialog.exec() == QDialog::Rejected) {
        return;
    }

    ui->textEdit->print(&printer);
}

//
// ===================== Edit =====================
//
void MainWindow::on_actionUndo_triggered() { ui->textEdit->undo(); }
void MainWindow::on_actionRedo_triggered() { ui->textEdit->redo(); }
void MainWindow::on_actionCut_triggered()  { ui->textEdit->cut(); }
void MainWindow::on_actionCopy_triggered() { ui->textEdit->copy(); }
void MainWindow::on_actionPaste_triggered(){ ui->textEdit->paste(); }
void MainWindow::on_actionDelete_triggered(){ ui->textEdit->textCursor().removeSelectedText(); }
void MainWindow::on_actionSelectAll_triggered(){ ui->textEdit->selectAll(); }

//
// ===================== View =====================
//
void MainWindow::on_actionZoomIn_triggered()
{
    zoomFactor += 0.1;
    ui->textEdit->zoomIn(1);
}

void MainWindow::on_actionZoomOut_triggered()
{
    zoomFactor -= 0.1;
    ui->textEdit->zoomOut(1);
}

void MainWindow::on_actionResetZoom_triggered()
{
    ui->textEdit->setFontPointSize(12);
    zoomFactor = 1.0;
}

void MainWindow::on_actionFullScreen_triggered()
{
    if (isFullScreen())
        showNormal();
    else
        showFullScreen();
}

//
// ===================== Format =====================
//
void MainWindow::on_actionFont_triggered()
{
    bool ok;
    QFont font = QFontDialog::getFont(&ok, ui->textEdit->font(), this);
    if (ok)
        ui->textEdit->setFont(font);
}

void MainWindow::on_actionParagraph_triggered()
{
    QMessageBox::information(this, "段落設定",
                             "此處可加入段落功能：\n左對齊、置中、右對齊、兩端對齊…");
}

//
// ===================== Tools =====================
//
void MainWindow::on_actionSettings_triggered()
{
    QMessageBox::information(this, "設定", "這裡可以加入設定視窗。");
}

void MainWindow::on_actionCustomize_triggered()
{
    QMessageBox::information(this, "自訂工具列", "這裡可以加入工具列自訂功能。");
}

//
// ===================== Help =====================
//
void MainWindow::on_actionHelp_triggered()
{
    QMessageBox::information(this, "說明", "這是說明內容。");
}

void MainWindow::on_actionAbout_triggered()
{
    QMessageBox::about(this, "關於本程式",
                       "Qt 文書編輯器範例\n\n作者：ChatGPT\n版本：1.0");
}
