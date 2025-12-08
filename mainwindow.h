#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // File
    void on_actionNew_triggered();
    void on_actionOpen_triggered();
    void on_actionSave_triggered();
    void on_actionSaveAs_triggered();
    void on_actionPrint_triggered();

    // Edit
    void on_actionUndo_triggered();
    void on_actionRedo_triggered();
    void on_actionCut_triggered();
    void on_actionCopy_triggered();
    void on_actionPaste_triggered();
    void on_actionDelete_triggered();
    void on_actionSelectAll_triggered();

    // View
    void on_actionZoomIn_triggered();
    void on_actionZoomOut_triggered();
    void on_actionResetZoom_triggered();
    void on_actionFullScreen_triggered();

    // Format
    void on_actionFont_triggered();
    void on_actionParagraph_triggered();

    // Tools
    void on_actionSettings_triggered();
    void on_actionCustomize_triggered();

    // Help
    void on_actionHelp_triggered();
    void on_actionAbout_triggered();

private:
    Ui::MainWindow *ui;

    QString currentFilePath;   // 記錄目前開啟檔案
    double zoomFactor = 1.0;   // 文字縮放比例
    void saveToFile(const QString &path);
};

#endif // MAINWINDOW_H
