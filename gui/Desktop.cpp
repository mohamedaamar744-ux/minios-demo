#include "Desktop.h"
#include <QEvent>
#include <QHBoxLayout>
#include <QLabel>
#include <QMouseEvent>
#include <QPushButton>
#include <QScrollArea>
#include <QSizeGrip>
#include <QVBoxLayout>

AppWindow::AppWindow(const QString& title, QWidget* content, QWidget* parent) : QFrame(parent)
{
    setObjectName("appWindow");
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(1, 1, 1, 1);
    layout->setSpacing(0);

    m_bar = new QWidget;
    m_bar->setObjectName("titleBar");
    m_bar->setAttribute(Qt::WA_StyledBackground);
    auto* bar = new QHBoxLayout(m_bar);
    bar->setContentsMargins(12, 2, 4, 2);
    bar->addWidget(new QLabel(title));
    bar->addStretch();
    auto control = [&](const QString& s, const QString& tip) {
        auto* b = new QPushButton(s);
        b->setObjectName("windowButton");
        b->setToolTip(tip);
        bar->addWidget(b);
        return b;
    };
    connect(control("—", "Minimize"), &QPushButton::clicked, this, &QWidget::hide);
    connect(control("▢", "Maximize or restore"), &QPushButton::clicked, this, [this] {
        if (m_maximized) { m_maximized = false; setGeometry(m_normal); }
        else maximize();
    });
    connect(control("✕", "Close"), &QPushButton::clicked, this, &QWidget::hide);
    m_bar->installEventFilter(this);
    layout->addWidget(m_bar);

    auto* scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setWidget(content);
    layout->addWidget(scroll, 1);
    layout->addWidget(new QSizeGrip(this), 0, Qt::AlignRight);
}

void AppWindow::maximize()
{
    if (!m_maximized) m_normal = geometry();
    m_maximized = true;
    setGeometry(parentWidget()->rect().adjusted(0, 0, -1, -1));
}

bool AppWindow::eventFilter(QObject* o, QEvent* e)
{
    if (o == m_bar && e->type() == QEvent::MouseButtonPress) {
        raise();
        m_drag = static_cast<QMouseEvent*>(e)->globalPosition().toPoint() - pos();
    } else if (o == m_bar && e->type() == QEvent::MouseMove && !m_maximized) {
        QPoint to = static_cast<QMouseEvent*>(e)->globalPosition().toPoint() - m_drag;
        to.setX(qBound(0, to.x(), qMax(0, parentWidget()->width() - 80)));
        to.setY(qBound(0, to.y(), qMax(0, parentWidget()->height() - 40)));
        move(to);
    }
    return QFrame::eventFilter(o, e);
}

Desktop::Desktop(QWidget* parent) : QWidget(parent)
{
    m_icons = new QWidget(this);
    auto* l = new QVBoxLayout(m_icons);
    l->setContentsMargins(8, 8, 8, 8);
}

void Desktop::addApp(const QString& key, const QString& title, QWidget* content)
{
    auto* window = new AppWindow(title, content, this);
    window->hide();
    m_apps[key] = window;
    if (key == "processes" || key == "scheduling" || key == "memory" || key == "performance") {
        auto* icon = new QPushButton(title);
        icon->setObjectName("desktopIcon");
        connect(icon, &QPushButton::clicked, this, [this, key] { open(key); });
        m_icons->layout()->addWidget(icon);
        m_icons->adjustSize();
    }
}

void Desktop::open(const QString& key)
{
    AppWindow* w = m_apps.value(key);
    if (!w) return;
    for (AppWindow* other : m_apps) other->hide();
    w->show();
    w->raise();
    w->maximize();
    emit opened(key);
}

void Desktop::showDesktop()
{
    for (AppWindow* w : m_apps) w->hide();
    emit opened(QString());
}

bool Desktop::isOpen(const QString& key) const { return m_apps.value(key)->isVisible(); }

void Desktop::resizeEvent(QResizeEvent*)
{
    for (AppWindow* w : m_apps)
        if (w->isVisible()) w->maximize();
}
