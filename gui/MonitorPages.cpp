// Overview, Ready Queue, CPU Monitor and Memory.
#include "Pages.h"
#include <QScrollArea>

Page::Page(SimulationController* c) : m_c(c), m_layout(new QVBoxLayout(this))
{
    m_layout->setContentsMargins(14, 12, 14, 12);
    m_layout->setSpacing(10);
}

static QString processCard(const OperatingSystem& os)
{
    const Process* p = lastOnCpu(os);
    if (!p) return "<h2>Idle</h2>No process used the CPU in the last tick.";
    return QString("<h2 style='color:%1'>P%2 %3</h2>State: <b>%4</b><br>Priority: <b>%5</b><br>"
                   "Ran during tick %6 to %7<br>Executed %8 of %9 ticks, <b>%10 remaining</b>")
        .arg(processColor(p->getProcessId()).name()).arg(p->getProcessId())
        .arg(qs(p->getName()).toHtmlEscaped(), qs(processStateToString(p->getState())))
        .arg(p->getPriority()).arg(os.getCurrentTick() - 1).arg(os.getCurrentTick())
        .arg(p->getBurstTime() - p->getRemainingTime()).arg(p->getBurstTime())
        .arg(p->getRemainingTime());
}

OverviewPage::OverviewPage(SimulationController* c) : Page(c)
{
    auto* row = new QHBoxLayout;
    row->addWidget(panel("CPU", m_cpu = text()));
    row->addWidget(panel("Ready Queue", m_queue = text()));
    row->addWidget(panel("Memory in use", m_memory = text()));
    m_layout->addLayout(row);
    m_layout->addWidget(panel("Process state transitions", m_diagram = new StateDiagram(c)));
    m_layout->addWidget(panel("Scheduler and progress", m_summary = text()));
    m_layout->addStretch();
}

void OverviewPage::refresh()
{
    m_cpu->setText(processCard(os()));
    QStringList q;
    for (int i = 0; i < os().getReadyQueue().getCount(); i++)
        q << pn(os().getReadyQueue().at(i)->getProcessId());
    m_queue->setText(q.isEmpty() ? "Empty" : "<h2>" + q.join("  ") + "</h2>");
    m_memory->setText(QString("<h2>%1 KB</h2>of %2 KB<br>Reserved by the workload: %3 KB")
        .arg(os().getUsedMemory()).arg(os().getTotalMemory()).arg(os().getReservedMemory()));
    m_summary->setText(QString("Active scheduler: <b>%1</b><br>Clock: <b>%2</b> ticks<br>Processes: <b>%3</b>")
        .arg(qs(os().getActiveScheduler()->getName()).toHtmlEscaped())
        .arg(os().getCurrentTick()).arg(os().getProcessCount()));
    m_diagram->update();
}

QueuePage::QueuePage(SimulationController* c) : Page(c)
{
    auto* holder = new QWidget;
    m_chips = new QHBoxLayout(holder);
    auto* scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setWidget(holder);
    scroll->setMinimumHeight(130);
    m_layout->addWidget(panel("Queue now, front on the left (insertion order)", scroll));
    m_layout->addWidget(text("The front of the queue is not necessarily next: the scheduler picks by priority."));
    m_history = makeTable({"Tick", "Event", "Queue after the event"}, 220);
    m_layout->addWidget(panel("Insertions and removals", m_history), 1);
}

void QueuePage::refresh()
{
    clearLayout(m_chips);
    const ReadyQueue& q = os().getReadyQueue();
    for (int i = 0; i < q.getCount(); i++) {
        const Process* p = q.at(i);
        auto* chip = new QLabel(QString("Position %1\nP%2 %3\nPriority %4, %5 ticks left")
            .arg(i + 1).arg(p->getProcessId()).arg(qs(p->getName()))
            .arg(p->getPriority()).arg(p->getRemainingTime()));
        chip->setObjectName("chip");
        chip->setStyleSheet("border-top: 4px solid " + processColor(p->getProcessId()).name());
        chip->setFixedSize(180, 84);
        m_chips->addWidget(chip);
    }
    if (q.isEmpty()) m_chips->addWidget(new QLabel("The queue is empty."));
    m_chips->addStretch();

    // Events that changed the queue. A preempted process rejoined it just before the selection.
    m_history->setRowCount(0);
    for (const SimEvent& e : os().getEvents()) {
        if (e.type == EventType::AGED || e.type == EventType::FINISHED) continue;
        QStringList ids;
        for (int id : e.queue) ids << pn(id);
        const int row = m_history->rowCount();
        m_history->insertRow(row);
        QString what = describe(os(), e);
        if (e.type == EventType::PREEMPTED) what += " and rejoined the queue";
        setRow(m_history, row, {QString::number(e.tick), what, ids.join("  ")});
    }
    m_history->scrollToBottom();
}

CpuPage::CpuPage(SimulationController* c) : Page(c)
{
    auto* row = new QHBoxLayout;
    row->addWidget(panel("Process on the CPU", m_process = text()));
    row->addWidget(panel("Counters", m_stats = text()));
    m_layout->addLayout(row);
    auto* step = button("Step 1 tick", "cpuStep", true);
    connect(step, &QPushButton::clicked, c, &SimulationController::step);
    m_layout->addWidget(step, 0, Qt::AlignLeft);
    m_chart = new GanttChart(c, true);
    m_layout->addWidget(panel("Execution history", m_chart));
    m_log = makeTable({"Tick", "What happened"}, 180);
    m_log->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_layout->addWidget(panel("Scheduling decisions", m_log), 1);
}

void CpuPage::refresh()
{
    m_process->setText(processCard(os()));
    const SimulationMetrics m = os().computeMetrics();
    int busy = 0;
    for (int i = 0; i < os().getTimelineCount(); i++)
        busy += os().getTimelineEntry(i)->getSlice().getDuration();
    m_stats->setText(QString("CPU: <b>%1</b><br>Context switches: <b>%2</b><br>Preemptions: <b>%3</b>"
                             "<br>Busy: <b>%4 of %5 ticks</b>")
        .arg(lastOnCpu(os()) ? "busy" : "idle").arg(m.contextSwitches).arg(m.preemptions)
        .arg(busy).arg(os().getCurrentTick()));
    m_chart->refresh();
    m_log->setRowCount(0);
    for (const SimEvent& e : os().getEvents()) {
        const int row = m_log->rowCount();
        m_log->insertRow(row);
        setRow(m_log, row, {QString::number(e.tick), describe(os(), e)});
    }
    m_log->scrollToBottom();
}

MemoryPage::MemoryPage(SimulationController* c) : Page(c)
{
    m_total = text();
    m_bar = new MemoryBar(c);
    m_layout->addWidget(m_total);
    m_layout->addWidget(m_bar);
    m_layout->addWidget(text("MiniOS counts memory totals only (no addresses or blocks), so the bar shows shares. "
                             "A finished process releases its memory, but it still counts when adding "
                             "processes, because Reset brings it back."));
    m_table = makeTable({"Process", "Size", "State", "Holding memory now"}, 260);
    m_layout->addWidget(m_table, 1);
}

void MemoryPage::refresh()
{
    m_total->setText(QString("<h2>In use now: %1 of %2 KB</h2>Available for new processes: <b>%3 KB</b>")
        .arg(os().getUsedMemory()).arg(os().getTotalMemory())
        .arg(os().getTotalMemory() - os().getReservedMemory()));
    m_table->setRowCount(os().getProcessCount());
    for (int i = 0; i < os().getProcessCount(); i++) {
        const Process* p = os().getProcessAt(i);
        setRow(m_table, i, {pn(p->getProcessId()) + " " + qs(p->getName()),
                            QString("%1 KB").arg(p->getMemoryKB()),
                            qs(processStateToString(p->getState())),
                            p->getState() == ProcessState::TERMINATED ? "Released" : "Yes"});
        paintCell(m_table->item(i, 2), stateColor(p->getState()));
    }
    m_bar->update();
}
