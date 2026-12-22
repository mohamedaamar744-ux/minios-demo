#include "Pages.h"
#include <QCheckBox>
#include "ClickCombo.h"
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QSpinBox>

SchedulerPage::SchedulerPage(SimulationController* c) : Page(c)
{
    auto* bar = new QHBoxLayout;
    auto* make = button("+ Create scheduler", "createScheduler", true);
    auto* use = button("Use selected", "useScheduler");
    bar->addWidget(make);
    bar->addWidget(use);
    bar->addStretch();
    m_layout->addLayout(bar);
    m_table = makeTable({"ID", "Name", "Algorithm", "Preemptive", "Interval", "Step",
                         "Dispatches", "Active"}, 130);
    m_layout->addWidget(m_table);
    auto* row = new QHBoxLayout;
    auto* why = new QWidget;
    auto* whyLayout = new QVBoxLayout(why);
    whyLayout->setContentsMargins(0, 0, 0, 0);
    whyLayout->addWidget(m_whyNote = text());
    whyLayout->addWidget(m_why = makeTable({"Candidate", "Priority", "Arrival", "Result"}));
    row->addWidget(panel("Why the last process was selected", why));
    row->addWidget(panel("Priority changes (aging)", m_changes = makeTable({"Tick", "Process", "Change"})));
    m_layout->addLayout(row, 1);
    connect(make, &QPushButton::clicked, this, [this] { create(); });
    connect(use, &QPushButton::clicked, this, [this] {
        const int r = m_table->currentRow();
        if (r >= 0) m_c->selectScheduler(os().getSchedulerAt(r)->getSchedulerId());
    });
}

void SchedulerPage::create()
{
    QDialog d(this);
    d.setObjectName("schedulerDialog");
    d.setWindowTitle("Create scheduler");
    auto* form = new QFormLayout(&d);
    auto* name = new QLineEdit;
    auto* type = new ClickCombo;
    type->addItems({"Priority", "Aging Priority"});
    auto* preemptive = new QCheckBox("Preemptive");
    auto* interval = new QSpinBox; interval->setRange(1, 1000); interval->setValue(5);
    auto* step = new QSpinBox;     step->setRange(1, 10);
    interval->setEnabled(false);
    step->setEnabled(false);
    auto* error = text();
    error->setStyleSheet("color:#c0392b");
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    form->addRow("Name", name);
    form->addRow("Algorithm", type);
    form->addRow("", preemptive);
    form->addRow("Aging interval", interval);
    form->addRow("Aging step", step);
    form->addRow(error);
    form->addRow(buttons);
    // Aging fields are shown only for the Aging Priority algorithm
    auto showAging = [=, &d](int i) {
        for (QWidget* field : {static_cast<QWidget*>(interval), static_cast<QWidget*>(step)}) {
            field->setEnabled(i == 1);
            field->setVisible(i == 1);
            form->labelForField(field)->setVisible(i == 1);
        }
        d.adjustSize();
    };
    connect(type, &QComboBox::currentIndexChanged, &d, showAging);
    showAging(type->currentIndex());
    connect(buttons, &QDialogButtonBox::rejected, &d, &QDialog::reject);
    connect(buttons, &QDialogButtonBox::accepted, &d, [&] {
        QString why;
        if (m_c->createScheduler(type->currentIndex() ? SchedulerType::AGING_PRIORITY
                                                      : SchedulerType::PRIORITY,
                                 name->text(), preemptive->isChecked(),
                                 interval->value(), step->value(), why))
            d.accept();
        else
            error->setText(why);
    });
    d.resize(360, 280);
    d.exec();
}

void SchedulerPage::refresh()
{
    const int selected = m_table->currentRow();
    m_table->setRowCount(os().getSchedulerCount());
    for (int i = 0; i < os().getSchedulerCount(); i++) {
        const Scheduler* s = os().getSchedulerAt(i);
        const auto* base = dynamic_cast<const PriorityScheduler*>(s);
        const auto* aging = dynamic_cast<const AgingPriorityScheduler*>(s);
        setRow(m_table, i, {QString::number(s->getSchedulerId()), qs(s->getName()),
            aging ? "Aging Priority" : "Priority", s->isPreemptive() ? "Yes" : "No",
            aging ? QString::number(aging->getAgingInterval()) : "-",
            aging ? QString::number(aging->getAgingStep()) : "-",
            base ? QString::number(base->getDispatchCount()) : "-",
            s == os().getActiveScheduler() ? "● Active" : ""});
    }
    if (selected >= 0 && selected < m_table->rowCount()) m_table->selectRow(selected);

    const SimEvent* last = nullptr;
    m_changes->setRowCount(0);
    for (const SimEvent& e : os().getEvents()) {
        if (e.type == EventType::SELECTED) last = &e;
        if (e.type != EventType::AGED) continue;
        const int r = m_changes->rowCount();
        m_changes->insertRow(r);
        setRow(m_changes, r, {QString::number(e.tick), pn(e.processId),
                              QString("%1 → %2").arg(e.oldPriority).arg(e.newPriority)});
    }
    m_changes->scrollToBottom();

    m_why->setRowCount(0);
    if (!last) {
        m_whyNote->setText("No selection yet. Step the simulation.");
        return;
    }
    // The candidates and their values are what the scheduler actually saw
    m_whyNote->setText(QString("Tick %1: lowest priority number wins; ties go to the earlier arrival, "
                               "then the smaller ID.").arg(last->tick));
    int winnerPriority = 0, winnerArrival = 0;
    for (const Candidate& c : last->candidates)
        if (c.id == last->processId) { winnerPriority = c.priority; winnerArrival = c.arrival; }
    for (const Candidate& c : last->candidates) {
        const QString result = c.id == last->processId ? "Selected"
            : c.priority != winnerPriority ? "Higher number"
            : c.arrival != winnerArrival ? "Arrived later" : "Larger ID";
        const int r = m_why->rowCount();
        m_why->insertRow(r);
        setRow(m_why, r, {pn(c.id), QString::number(c.priority), QString::number(c.arrival), result});
    }
}
