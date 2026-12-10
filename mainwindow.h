#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>

class QTextEdit;
class QPushButton;

class MainWindow : public QWidget
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

    // Режим самопроверки: выполняет проверку окружения и возвращает отчёт
    // обычным текстом (используется ключом --self-check в main.cpp).
    QString runSelfCheck();
    bool selfCheckPassed() const;

private slots:
    void checkEnvironment();
    void showAbout();

private:
    void setupUi();
    void report(const QString &line);

    QTextEdit *m_report = nullptr;
    QPushButton *m_checkBtn = nullptr;
    QPushButton *m_aboutBtn = nullptr;
};

#endif // MAINWINDOW_H
