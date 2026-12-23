#include "Pages.h"
#include "ClickCombo.h"
#include <QComboBox>
#include <QGridLayout>
#include <QMessageBox>

ComparisonPage::ComparisonPage(SimulationController* c) : Page(c)
{
    m_a = new ClickCombo;
    m_b = new ClickCombo;
    m_run = button("Compare", "compare", true);
    auto* top = new QHBoxLayout;
    top->addWidget(m_a, 1);
    top->addWidget(new QLabel("compare with"));
    top->addWidget(m_b, 1);
    top->addWidget(m_run);
    m_layout->addLayout(top);
    m_layout->addWidget(m_note = text());
    const char* titles[] = {"Average waiting time", "Average turnaround time",
                            "CPU utilization", "Context switches"};
    const char* units[] = {" ticks", " ticks", " %", ""};
    auto* grid = new QGridLayout;
    for (int i = 0; i < 4; i++) {
        m_charts[i] = new BarChart(titles[i], units[i]);
        grid->addWidget(m_charts[i], i / 2, i % 2);
    }
    m_layout->addLayout(grid);
    m_table = makeTable({"Measure", "First", "Second"}, 200);
    m_layout->addWidget(m_table, 1);
    connect(m_run, &QPushButton::clicked, this, [this] { run(); });
}

void ComparisonPage::run()
{
    if (os().getCurrentTick() > 0 &&
        QMessageBox::question(this, "Compare schedulers",
            "Comparing replays the workload and resets the current simulation. Continue?")
            != QMessageBox::Yes)
        return;
    const int first = m_a->currentData().toInt(), second = m_b->currentData().toInt();
    const QString nameA = m_a->currentText(), nameB = m_b->currentText();
    SimulationMetrics a, b;
    if (!m_c->compare(first, second, a, b)) {
        m_note->setText("Choose two different schedulers.");
        return;
    }
    m_charts[0]->setValues(nameA, a.avgWaiting, nameB, b.avgWaiting);
    m_charts[1]->setValues(nameA, a.avgTurnaround, nameB, b.avgTurnaround);
    m_charts[2]->setValues(nameA, a.cpuUtilization, nameB, b.cpuUtilization);
    m_charts[3]->setValues(nameA, a.contextSwitches, nameB, b.contextSwitches);
    auto num = [](double v) { return QString::number(v, 'g', 6); };
    m_table->setHorizontalHeaderLabels({"Measure", nameA, nameB});
    m_table->setRowCount(6);
    setRow(m_table, 0, {"Average waiting time", num(a.avgWaiting), num(b.avgWaiting)});
    setRow(m_table, 1, {"Average turnaround time", num(a.avgTurnaround), num(b.avgTurnaround)});
    setRow(m_table, 2, {"CPU utilization (%)", num(a.cpuUtilization), num(b.cpuUtilization)});
    setRow(m_table, 3, {"Context switches", num(a.contextSwitches), num(b.contextSwitches)});
    setRow(m_table, 4, {"Preemptions", num(a.preemptions), num(b.preemptions)});
    setRow(m_table, 5, {"Completed processes", num(a.completed), num(b.completed)});
    m_note->setText("Results for the current workload.");
}

void ComparisonPage::refresh()
{
    QString signature = QString::number(os().getSchedulerCount()) + "|";
    for (int i = 0; i < os().getProcessCount(); i++) {
        const Process* p = os().getProcessAt(i);
        signature += QString("%1,%2,%3,%4;").arg(p->getProcessId()).arg(p->getArrivalTime())
                         .arg(p->getBurstTime()).arg(p->getOriginalPriority());
    }
    if (signature != m_signature) {       // old results no longer match the workload
        m_signature = signature;
        for (auto* chart : m_charts) chart->clear();
        m_table->setRowCount(0);
        m_note->setText("Both schedulers replay the same processes from tick 0, then the simulation resets.");
        const int a = m_a->currentIndex(), b = m_b->currentIndex();
        m_a->clear();
        m_b->clear();
        for (int i = 0; i < os().getSchedulerCount(); i++) {
            const Scheduler* s = os().getSchedulerAt(i);
            const QString name = QString("%1 (ID %2)").arg(qs(s->getName())).arg(s->getSchedulerId());
            m_a->addItem(name, s->getSchedulerId());
            m_b->addItem(name, s->getSchedulerId());
        }
        m_a->setCurrentIndex(a >= 0 && a < m_a->count() ? a : 0);
        m_b->setCurrentIndex(b >= 0 && b < m_b->count() ? b : 1);
        // Compare against the scheduler in use, unless it is already the first choice
        const int active = m_b->findData(os().getActiveScheduler()->getSchedulerId());
        if (active >= 0 && active != m_a->currentIndex()) m_b->setCurrentIndex(active);
    }
    m_run->setEnabled(os().getProcessCount() > 0);
}
