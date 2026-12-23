// Gantt Timeline and Simulation Control.
#include "Pages.h"
#include <QScrollArea>
#include <QSlider>
#include <QSpinBox>

TimelinePage::TimelinePage(SimulationController* c) : Page(c)
{
    auto* bar = new QHBoxLayout;
    auto* in = button("Zoom in", "zoomIn");
    auto* out = button("Zoom out", "zoomOut");
    bar->addWidget(in);
    bar->addWidget(out);
    bar->addStretch();
    bar->addWidget(new QLabel("▼ context switch     red edge: preemption"));
    m_layout->addLayout(bar);
    m_chart = new GanttChart(c, false);
    auto* scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setWidget(m_chart);
    scroll->setMinimumHeight(150);
    m_layout->addWidget(panel("Execution history", scroll));
    m_table = makeTable({"Entry", "Process", "Start", "End", "Duration", "Status", "Scheduler"}, 200);
    m_layout->addWidget(m_table, 1);
    connect(in, &QPushButton::clicked, this, [this] { m_chart->zoom(8); });
    connect(out, &QPushButton::clicked, this, [this] { m_chart->zoom(-8); });
}

void TimelinePage::refresh()
{
    m_table->setRowCount(os().getTimelineCount());
    for (int i = 0; i < os().getTimelineCount(); i++) {
        const GanttEntry* e = os().getTimelineEntry(i);
        setRow(m_table, i, {QString::number(e->getEntryId()), pn(e->getProcess()->getProcessId()),
            QString::number(e->getSlice().getStartTick()), QString::number(e->getSlice().getEndTick()),
            QString::number(e->getSlice().getDuration()), qs(entryStatusToString(e->getStatus())),
            qs(e->getScheduler()->getName())});
    }
    m_chart->refresh();
}

ControlPage::ControlPage(SimulationController* c) : Page(c)
{
    auto* bar = new QHBoxLayout;
    m_start = button("▶ Start", "start", true);
    m_pause = button("Pause", "pause");
    m_resume = button("Resume", "resume");
    m_step = button("Step 1 tick", "step");
    m_reset = button("↺ Reset", "reset");
    for (QPushButton* b : {m_start, m_pause, m_resume, m_step, m_reset}) bar->addWidget(b);
    bar->addStretch();
    m_layout->addLayout(bar);

    auto* run = new QHBoxLayout;
    m_ticks = new QSpinBox;
    m_ticks->setRange(1, 1000);
    m_ticks->setValue(5);
    m_ticks->setSuffix(" ticks");
    m_run = button("Run", "runTicks");
    m_all = button("Run all", "runToEnd");
    run->addWidget(new QLabel("Run a number of ticks"));
    run->addWidget(m_ticks);
    run->addWidget(m_run);
    run->addWidget(m_all);
    run->addStretch();
    m_layout->addLayout(run);

    auto* row = new QHBoxLayout;
    row->addWidget(panel("What each step does", text(
        "1. Admit processes whose arrival time has come.<br>"
        "2. If the CPU is free, or the scheduler is preemptive, select a process (after aging).<br>"
        "3. Run it for one tick.<br>4. Finish it if no time remains.")));
    row->addWidget(panel("What happened in the last step", m_last = text()));
    m_layout->addLayout(row);
    m_log = makeTable({"Tick", "Event"}, 200);
    m_log->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_layout->addWidget(panel("Event log", m_log), 1);

    connect(m_start, &QPushButton::clicked, c, &SimulationController::start);
    connect(m_resume, &QPushButton::clicked, c, &SimulationController::start);
    connect(m_pause, &QPushButton::clicked, c, &SimulationController::pause);
    connect(m_step, &QPushButton::clicked, c, &SimulationController::step);
    connect(m_reset, &QPushButton::clicked, c, &SimulationController::reset);
    connect(m_all, &QPushButton::clicked, c, &SimulationController::runToEnd);
    connect(m_run, &QPushButton::clicked, this, [this] { m_c->runTicks(m_ticks->value()); });
}

void ControlPage::refresh()
{
    QStringList last;
    m_log->setRowCount(0);
    for (const SimEvent& e : os().getEvents()) {
        const int r = m_log->rowCount();
        m_log->insertRow(r);
        setRow(m_log, r, {QString::number(e.tick), describe(os(), e)});
        if (e.tick == os().getCurrentTick() - 1) last << describe(os(), e).toHtmlEscaped();
    }
    m_log->scrollToBottom();
    const Process* p = lastOnCpu(os());
    if (os().getCurrentTick() > 0)
        last << (p ? QString("P%1 ran for one tick, %2 left").arg(p->getProcessId()).arg(p->getRemainingTime())
                   : QString("The CPU was idle"));
    m_last->setText(last.isEmpty() ? "Nothing yet." : last.join("<br>"));

    const auto state = m_c->runState();
    const bool can = m_c->canStep();
    const bool running = state == SimulationController::Run::Running;
    m_start->setEnabled(can && state == SimulationController::Run::Stopped);
    m_pause->setEnabled(running);
    m_resume->setEnabled(state == SimulationController::Run::Paused);
    m_step->setEnabled(can && !running);
    m_run->setEnabled(can && !running);
    m_all->setEnabled(can);
    m_reset->setEnabled(os().getCurrentTick() > 0);
}
