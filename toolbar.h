#ifndef TOOLBAR_H
#define TOOLBAR_H

#include <QObject>
#include <QWidget>
#include <QToolBar>
#include <QComboBox>

class MainWindow; // forward declaration

class ToolBar : public QObject
{
    Q_OBJECT
public:
    explicit ToolBar(MainWindow *parent = nullptr);
    QToolBar* createToolBar();
    void updateBaudrateCombo(int value);
    void setConnectActionText(const QString &text);
signals:
    void connectRequest(); // signal for a request to get the connection
    void showGraphRequest();
    void configureGraphRequest();
private slots:
    void onConnectActionTriggered();
    void onConnected();
    void onDisconnected();
    void onShowGraphTriggered();
    void onConfigureGraphTriggered();
private:
    MainWindow *m_mainWindow;
    QToolBar *m_toolBar;
    QAction *m_connectAction;
    QComboBox *m_scaleBox;
    QAction *m_showGraphAction;
    QAction *m_configureAction;
    int m_baudRate;


};

#endif // TOOLBAR_H
