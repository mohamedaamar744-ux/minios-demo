#include "MainWindow.h"
#include "Desktop.h"
#include "Pages.h"
#include "ClickCombo.h"
#include <QComboBox>
#include <QMenu>
#include <QScrollArea>
#include <QSlider>
#include <QStatusBar>
#include <QWidgetAction>

namespace {
struct App { const char *key, *dock, *title; };
const App APPS[] = {
    {"overview", "Overview", "System Overview"}, {"processes", "Processes", "Process Manager"},
    {"scheduling", "Scheduling", "CPU Scheduling"}, {"queue", "Ready Queue", "Ready Queue"},
    {"cpu", "CPU", "CPU Monitor"}, {"memory", "Memory", "Memory"},
    {"timeline", "Timeline", "Gantt Timeline"}, {"control", "Control", "Simulation Control"},
    {"performance", "Performance", "Performance"}, {"system", "System", "System information and settings"}};
}

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent)
{
    setWindowTitle("MiniOS");
    setMinimumSize(1180, 700);

    m_desktop = new Desktop;
    auto add = [this](const char* key, const char* title, Page* page) {
        m_desktop->addApp(key, title, page);
        connect(&m_c, &SimulationController::changed, page, &Page::refresh);
        page->refresh();
    };
    Page* pages[] = {new OverviewPage(&m_c), new ProcessPage(&m_c), new SchedulerPage(&m_c),
                     new QueuePage(&m_c), new CpuPage(&m_c), new MemoryPage(&m_c),
                     new TimelinePage(&m_c), new ControlPage(&m_c), new ComparisonPage(&m_c),
                     new SystemPage(&m_c)};
    for (int i = 0; i < 10; i++) add(APPS[i].key, APPS[i].title, pages[i]);

    auto* central = new QWidget;
    auto* outer = new QVBoxLayout(central);
    outer->setContentsMargins(0, 0, 0, 0);
    outer->setSpacing(0);
    outer->addWidget(buildTopBar());
    auto* body = new QHBoxLayout;
    body->setSpacing(10);
    body->addWidget(buildDock());
    auto* middle = new QVBoxLayout;
    middle->setContentsMargins(0, 8, 0, 8);
    auto* work = new QHBoxLayout;
    work->addWidget(m_desktop, 1);
    work->addWidget(buildSide());
    middle->addLayout(work, 1);
    m_strip = new GanttChart(&m_c, true);
    auto* strip = panel("Tickline: execution history (▼ context switch, red edge preemption)", m_strip);
    strip->setFixedHeight(128);
    middle->addWidget(strip);
    body->addLayout(middle, 1);
    body->addSpacing(8);
    outer->addLayout(body, 1);
    setCentralWidget(central);

    connect(&m_c, &SimulationController::changed, this, [this] { refreshChrome(); });
    connect(&m_c, &SimulationController::message, this,
            [this](const QString& s) { statusBar()->showMessage(s, 6000); });
    connect(m_desktop, &Desktop::opened, this, [this](const QString& key) {
        for (auto it = m_dock.begin(); it != m_dock.end(); ++it) it.value()->setChecked(it.key() == key);
    });
    refreshChrome();
}

QWidget* MainWindow::buildTopBar()
{
    auto* top = new QWidget;
    top->setObjectName("topBar");
    top->setAttribute(Qt::WA_StyledBackground);
    auto* l = new QHBoxLayout(top);
    m_menu = button("▦ MiniOS", "menuButton");
    m_tick = new QLabel;
    m_tick->setObjectName("clock");
    m_start = button("▶ Start", "topStart", true);
    m_pause = button("Pause", "topPause");
    m_resume = button("Resume", "topResume");
    m_step = button("Step 1 tick", "topStep");
    m_reset = button("↺ Reset", "topReset");
    auto* speed = new QSlider(Qt::Horizontal);
    speed->setRange(1, 10);
    speed->setValue(3);
    speed->setFixedWidth(100);
    m_scheduler = new ClickCombo;
    m_scheduler->setMinimumWidth(170);
    m_memory = new QLabel;
    for (QWidget* w : {static_cast<QWidget*>(m_menu), static_cast<QWidget*>(m_tick),
                       static_cast<QWidget*>(m_start), static_cast<QWidget*>(m_pause),
                       static_cast<QWidget*>(m_resume), static_cast<QWidget*>(m_step),
                       static_cast<QWidget*>(m_reset)})
        l->addWidget(w);
    l->addWidget(new QLabel("Speed"));
    l->addWidget(speed);
    l->addStretch();
    l->addWidget(m_scheduler);
    l->addWidget(m_memory);

    connect(m_menu, &QPushButton::clicked, this, [this] { showMenu(); });
    connect(m_start, &QPushButton::clicked, &m_c, &SimulationController::start);
    connect(m_resume, &QPushButton::clicked, &m_c, &SimulationController::start);
    connect(m_pause, &QPushButton::clicked, &m_c, &SimulationController::pause);
    connect(m_step, &QPushButton::clicked, &m_c, &SimulationController::step);
    connect(m_reset, &QPushButton::clicked, &m_c, &SimulationController::reset);
    connect(speed, &QSlider::valueChanged, &m_c, [this](int v) { m_c.setInterval(1800 / v); });
    connect(m_scheduler, &QComboBox::activated, this,
            [this](int i) { m_c.selectScheduler(m_scheduler->itemData(i).toInt()); });
    return top;
}

QWidget* MainWindow::buildDock()
{
    auto* dock = new QWidget;
    dock->setObjectName("dock");
    dock->setAttribute(Qt::WA_StyledBackground);
    dock->setFixedWidth(104);
    auto* l = new QVBoxLayout(dock);
    l->setContentsMargins(4, 6, 4, 6);
    l->setSpacing(2);
    for (const App& a : APPS) {
        auto* b = button(a.dock, a.key);
        b->setCheckable(true);
        const QString key = a.key;
        connect(b, &QPushButton::clicked, this, [this, key] { m_desktop->open(key); });
        m_dock[key] = b;
        l->addWidget(b);
    }
    l->addStretch();
    auto* home = button("Desktop", "showDesktop");
    connect(home, &QPushButton::clicked, m_desktop, &Desktop::showDesktop);
    l->addWidget(home);
    return dock;
}

QWidget* MainWindow::buildSide()
{
    auto* side = new QWidget;
    side->setFixedWidth(230);
    auto* l = new QVBoxLayout(side);
    l->setContentsMargins(0, 0, 0, 0);
    l->addWidget(panel("On the CPU", m_cpu = text()));
    auto* holder = new QWidget;
    m_queue = new QVBoxLayout(holder);
    m_queue->setContentsMargins(0, 0, 0, 0);
    auto* scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setWidget(holder);
    l->addWidget(panel("Ready Queue", scroll), 1);
    l->addWidget(panel("States", m_states = text()));
    return side;
}

// Every console menu option has an entry here
void MainWindow::showMenu()
{
    QMenu menu(this);
    auto section = [&](const QString& title) {      // bold, non-clickable heading
        if (!menu.isEmpty()) menu.addSeparator();
        QAction* heading = menu.addAction(title.toUpper());
        heading->setEnabled(false);
        QFont bold = heading->font();
        bold.setBold(true);
        heading->setFont(bold);
    };
    auto open = [&](const QString& caption, const QString& key) {
        menu.addAction(caption, this, [this, key] { m_desktop->open(key); });
    };
    section("Processes");
    open("Add or view processes", "processes");
    open("View Ready Queue", "queue");
    open("Memory", "memory");
    section("Scheduling");
    open("Create, select and view schedulers", "scheduling");
    open("Compare schedulers", "performance");
    section("Simulation");
    open("Run ticks or run all", "control");
    menu.addAction("Step one tick", &m_c, &SimulationController::step);
    menu.addAction("Reset", &m_c, &SimulationController::reset);
    open("View timeline", "timeline");
    section("MiniOS");
    open("System overview", "overview");
    open("Settings and about", "system");
    menu.addAction("Exit", this, &QWidget::close);
    menu.exec(m_menu->mapToGlobal(QPoint(0, m_menu->height())));
}

void MainWindow::refreshChrome()
{
    const OperatingSystem& os = m_c.os();
    m_tick->setText(QString("Tick %1").arg(os.getCurrentTick()));
    m_memory->setText(QString("Memory %1 / %2 KB").arg(os.getUsedMemory()).arg(os.getTotalMemory()));

    m_scheduler->clear();
    for (int i = 0; i < os.getSchedulerCount(); i++) {
        const Scheduler* s = os.getSchedulerAt(i);
        m_scheduler->addItem(qs(s->getName()), s->getSchedulerId());
        if (s == os.getActiveScheduler()) m_scheduler->setCurrentIndex(i);
    }
    const Process* p = lastOnCpu(os);
    m_cpu->setText(p ? QString("<h2 style='color:%1'>P%2 %3</h2>%4, priority %5<br>%6 of %7 ticks left")
                           .arg(processColor(p->getProcessId()).name()).arg(p->getProcessId())
                           .arg(qs(p->getName()).toHtmlEscaped(), qs(processStateToString(p->getState())))
                           .arg(p->getPriority()).arg(p->getRemainingTime()).arg(p->getBurstTime())
                     : QString("<h2>Idle</h2>"));
    clearLayout(m_queue);
    const ReadyQueue& q = os.getReadyQueue();
    for (int i = 0; i < q.getCount(); i++) {
        const Process* w = q.at(i);
        auto* chip = new QLabel(QString("%1. P%2 %3\nPriority %4").arg(i + 1).arg(w->getProcessId())
                                    .arg(qs(w->getName())).arg(w->getPriority()));
        chip->setObjectName("chip");
        chip->setStyleSheet("border-left: 4px solid " + processColor(w->getProcessId()).name());
        m_queue->addWidget(chip);
    }
    if (q.isEmpty()) m_queue->addWidget(new QLabel("Empty"));
    m_queue->addStretch();

    int count[4] = {0, 0, 0, 0};
    for (int i = 0; i < os.getProcessCount(); i++)
        count[static_cast<int>(os.getProcessAt(i)->getState())]++;
    QStringList states;
    for (int s = 0; s < 4; s++)
        states << QString("%1: <b>%2</b>").arg(qs(processStateToString(static_cast<ProcessState>(s)))).arg(count[s]);
    m_states->setText(states.join("<br>"));

    const auto run = m_c.runState();
    const bool can = m_c.canStep();
    m_start->setEnabled(can && run == SimulationController::Run::Stopped);
    m_pause->setEnabled(run == SimulationController::Run::Running);
    m_resume->setEnabled(run == SimulationController::Run::Paused);
    m_step->setEnabled(can && run != SimulationController::Run::Running);
    m_reset->setEnabled(os.getCurrentTick() > 0);
    m_strip->refresh();
}
