// The desktop area and its application windows (drag, maximize, close).
#pragma once
#include <QFrame>
#include <QMap>
#include <QWidget>

class AppWindow : public QFrame
{
public:
    AppWindow(const QString& title, QWidget* content, QWidget* parent);
    void maximize();
protected:
    bool eventFilter(QObject* o, QEvent* e) override;
    void mousePressEvent(QMouseEvent*) override { raise(); }
private:
    QWidget* m_bar;
    QPoint m_drag;
    QRect m_normal;
    bool m_maximized = false;
};

class Desktop : public QWidget
{
    Q_OBJECT
public:
    explicit Desktop(QWidget* parent = nullptr);
    void addApp(const QString& key, const QString& title, QWidget* content);
    void open(const QString& key);
    void showDesktop();
    bool isOpen(const QString& key) const;
signals:
    void opened(const QString& key);
protected:
    void resizeEvent(QResizeEvent*) override;
private:
    QMap<QString, AppWindow*> m_apps;
    QWidget* m_icons;
};
