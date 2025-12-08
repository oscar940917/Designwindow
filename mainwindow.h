#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class QTextEdit;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    // File menu slots
    void onNewFile();
    void onOpenFile();
    void onSaveFile();
    void onSaveAsFile();
    void onPrint();
    
    // Edit menu slots
    void onUndo();
    void onRedo();
    void onCut();
    void onCopy();
    void onPaste();
    void onDelete();
    void onSelectAll();
    
    // View menu slots
    void onZoomIn();
    void onZoomOut();
    void onResetZoom();
    void onFullScreen();
    
    // Format menu slots
    void onFont();
    void onParagraph();
    
    // Tools menu slots
    void onSettings();
    void onCustomize();
    
    // Help menu slots
    void onHelp();
    void onAbout();
    
    // Document modification tracking
    void onDocumentModified();

private:
    Ui::MainWindow *ui;
    QTextEdit *textEdit;
    QString currentFileName;
    bool isModified;
    qreal currentZoomFactor;
    int originalFontSize;
    
    void setupTextEditor();
    void connectActions();
    bool maybeSave();
    void setCurrentFileName(const QString &fileName);
    void updateWindowTitle();
};

#endif // MAINWINDOW_H
