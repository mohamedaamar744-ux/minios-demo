#include "Pages.h"
#include <QButtonGroup>
#include "ClickCombo.h"
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QMessageBox>
#include <QRadioButton>
#include <QSpinBox>

ProcessPage::ProcessPage(SimulationController* c) : Page(c)
{
    auto* bar = new QHBoxLayout;
    auto* add = button("+ Add process", "addProcess", true);
    m_edit = button("Edit", "editProcess");
    m_remove = button("Remove", "removeProcess");
    m_search = new QLineEdit;
    m_search->setPlaceholderText("Search name or ID");
    m_search->setMaximumWidth(200);
    m_state = new ClickCombo;
    m_state->addItems({"All states", "NEW", "READY", "RUNNING", "TERMINATED"});
    m_class = new ClickCombo;
    m_class->addItems({"All classes", "INTERACTIVE", "BATCH", "SYSTEM"});
    bar->addWidget(add);
    bar->addWidget(m_edit);
    bar->addWidget(m_remove);
    bar->addStretch();
    bar->addWidget(m_search);
    bar->addWidget(m_state);
    bar->addWidget(m_class);
    m_layout->addLayout(bar);
    m_table = makeTable({"ID", "Name", "Class", "Arrival", "Burst", "Left",
                         "Priority (orig.)", "Memory", "State"}, 260);
    m_layout->addWidget(m_table, 1);
    m_layout->addWidget(panel("Selected process", m_details = text()));

    connect(add, &QPushButton::clicked, this, [this] { edit(0); });
    connect(m_edit, &QPushButton::clicked, this, [this] { edit(selectedId()); });
    connect(m_remove, &QPushButton::clicked, this, [this] { removeSelected(); });
    connect(m_search, &QLineEdit::textChanged, this, [this] { refresh(); });
    connect(m_state, &QComboBox::currentTextChanged, this, [this] { refresh(); });
    connect(m_class, &QComboBox::currentTextChanged, this, [this] { refresh(); });
    connect(m_table, &QTableWidget::itemSelectionChanged, this, [this] { showDetails(); });
}

int ProcessPage::selectedId() const
{
    const auto rows = m_table->selectionModel()->selectedRows();
    if (rows.isEmpty()) return 0;
    return m_table->item(rows.first().row(), 0)->data(Qt::UserRole).toInt();
}

void ProcessPage::edit(int id)
{
    const Process* p = id ? processById(os(), id) : nullptr;
    QDialog d(this);
    d.setObjectName("processDialog");
    d.setWindowTitle(p ? "Edit " + pn(id) : "Add process");
    auto* form = new QFormLayout(&d);
    auto* name = new QLineEdit(p ? qs(p->getName()) : QString());
    name->setMaxLength(40);
    auto spin = [](int min, int max, int value) {
        auto* s = new QSpinBox;
        s->setRange(min, max);
        s->setValue(value);
        return s;
    };
    auto* arrival = spin(0, 1000, p ? p->getArrivalTime() : os().getCurrentTick());
    auto* burst = spin(1, 50, p ? p->getBurstTime() : 5);
    auto* priority = spin(1, 10, p ? p->getOriginalPriority() : 3);
    auto* memory = spin(16, 512, p ? p->getMemoryKB() : 64);
    // Radio buttons instead of a drop-down: the popup list did not work in the web build
    auto* cls = new QButtonGroup(&d);
    auto* classRow = new QHBoxLayout;
    const QStringList classNames{"INTERACTIVE", "BATCH", "SYSTEM"};
    for (int i = 0; i < classNames.size(); ++i) {
        auto* option = new QRadioButton(classNames[i]);
        cls->addButton(option, i);
        classRow->addWidget(option);
    }
    cls->button(p ? static_cast<int>(p->getProcessClass()) : 0)->setChecked(true);
    auto* error = text();
    error->setStyleSheet("color:#c0392b");
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    form->addRow("Name", name);
    form->addRow("Arrival time", arrival);
    form->addRow("Burst time (1-50)", burst);
    form->addRow("Priority (1 = highest)", priority);
    form->addRow("Memory KB (16-512)", memory);
    form->addRow("Class", classRow);
    form->addRow(error);
    form->addRow(buttons);
    connect(buttons, &QDialogButtonBox::rejected, &d, &QDialog::reject);
    connect(buttons, &QDialogButtonBox::accepted, &d, [&] {
        const auto kind = static_cast<ProcessClass>(cls->checkedId());
        QString why;
        const bool ok = id
            ? m_c->editProcess(id, name->text(), arrival->value(), burst->value(),
                               priority->value(), memory->value(), kind, why)
            : m_c->addProcess(name->text(), arrival->value(), burst->value(),
                              priority->value(), memory->value(), kind, why);
        if (ok) d.accept();
        else error->setText(why);     // the dialog stays open so the values can be fixed
    });
    d.resize(460, 320);
    d.exec();
}

void ProcessPage::removeSelected()
{
    const int id = selectedId();
    if (!id || QMessageBox::question(this, "Remove process", "Remove " + pn(id) + "?")
                   != QMessageBox::Yes)
        return;
    QString error;
    if (!m_c->removeProcess(id, error)) QMessageBox::warning(this, "Cannot remove", error);
}

void ProcessPage::showDetails()
{
    const int id = selectedId();
    const Process* p = id ? processById(os(), id) : nullptr;
    const bool editable = p && os().getCurrentTick() == 0;
    m_edit->setEnabled(editable);
    m_remove->setEnabled(editable);
    if (!p) {
        m_details->setText("Select a row. Edit and Remove work only at tick 0 (press Reset).");
        return;
    }
    auto v = [](int n) { return n < 0 ? QString("not finished") : QString::number(n); };
    m_details->setText(QString("<b>P%1 %2</b><br>Finish time: %3<br>Waiting: %4<br>Turnaround: %5"
                               "<br>Last priority change: tick %6")
        .arg(id).arg(qs(p->getName()).toHtmlEscaped(), v(p->getFinishTime()),
                     v(p->calculateWaiting()), v(p->calculateTurnaround()))
        .arg(p->getLastPriorityChangeTick()));
}

void ProcessPage::refresh()
{
    const int keep = selectedId();
    m_table->blockSignals(true);
    m_table->setRowCount(0);
    for (int i = 0; i < os().getProcessCount(); i++) {
        const Process* p = os().getProcessAt(i);
        const QString state = qs(processStateToString(p->getState()));
        const QString cls = qs(processClassToString(p->getProcessClass()));
        const QString find = m_search->text().trimmed();
        if (m_state->currentIndex() > 0 && state != m_state->currentText()) continue;
        if (m_class->currentIndex() > 0 && cls.compare(m_class->currentText(), Qt::CaseInsensitive) != 0) continue;
        if (!find.isEmpty() && !(pn(p->getProcessId()) + " " + qs(p->getName())).contains(find, Qt::CaseInsensitive))
            continue;
        const int row = m_table->rowCount();
        m_table->insertRow(row);
        setRow(m_table, row, {pn(p->getProcessId()), qs(p->getName()), cls,
            QString::number(p->getArrivalTime()), QString::number(p->getBurstTime()),
            QString::number(p->getRemainingTime()),
            QString("%1 (%2)").arg(p->getPriority()).arg(p->getOriginalPriority()),
            QString("%1 KB").arg(p->getMemoryKB()), state});
        m_table->item(row, 0)->setData(Qt::UserRole, p->getProcessId());
        paintCell(m_table->item(row, 0), processColor(p->getProcessId()), Qt::white);
        paintCell(m_table->item(row, 8), stateColor(p->getState()));
        if (p->getProcessId() == keep) m_table->selectRow(row);
    }
    m_table->blockSignals(false);
    showDetails();
}
