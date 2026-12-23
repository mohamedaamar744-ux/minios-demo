// Small helpers shared by the pages.
#pragma once
#include <QColor>
#include <QFrame>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>
#include "SimulationController.h"

inline QString qs(const std::string& s) { return QString::fromStdString(s); }
inline QString pn(int id) { return QString("P%1").arg(id); }

inline QColor processColor(int id)
{
    static const char* c[] = {"#4f6bbd", "#2f8f83", "#b9732f", "#7a5ea8",
                              "#b04a5a", "#5d7f3a", "#3c7a9e", "#8a6d3b"};
    return QColor(c[(id - 1) % 8]);
}

inline QColor stateColor(ProcessState s)
{
    switch (s) {
    case ProcessState::NEW:        return QColor("#e6e8ec");
    case ProcessState::READY:      return QColor("#fbeccb");
    case ProcessState::RUNNING:    return QColor("#cfeedb");
    default:                       return QColor("#e2dcef");
    }
}

// A titled white panel
inline QFrame* panel(const QString& title, QWidget* body)
{
    auto* f = new QFrame;
    f->setObjectName("panel");
    auto* l = new QVBoxLayout(f);
    auto* t = new QLabel(title);
    t->setObjectName("panelTitle");
    l->addWidget(t);
    l->addWidget(body);
    return f;
}

inline QLabel* text(const QString& s = QString())
{
    auto* l = new QLabel(s);
    l->setWordWrap(true);
    l->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    return l;
}

inline QPushButton* button(const QString& caption, const char* name, bool primary = false)
{
    auto* b = new QPushButton(caption);
    b->setObjectName(name);
    b->setProperty("primary", primary);
    b->setCursor(Qt::PointingHandCursor);
    return b;
}

inline QTableWidget* makeTable(const QStringList& headers, int minHeight = 160)
{
    auto* t = new QTableWidget(0, headers.size());
    t->setHorizontalHeaderLabels(headers);
    t->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    t->verticalHeader()->hide();
    t->verticalHeader()->setDefaultSectionSize(28);
    t->setEditTriggers(QAbstractItemView::NoEditTriggers);
    t->setSelectionBehavior(QAbstractItemView::SelectRows);
    t->setSelectionMode(QAbstractItemView::SingleSelection);
    t->setMinimumHeight(minHeight);
    return t;
}

inline QTableWidgetItem* cell(QTableWidget* t, int row, int col, const QString& s)
{
    auto* item = new QTableWidgetItem(s);
    item->setTextAlignment(Qt::AlignCenter);
    t->setItem(row, col, item);
    return item;
}

inline void setRow(QTableWidget* t, int row, const QStringList& cells)
{
    for (int c = 0; c < cells.size(); c++) cell(t, row, c, cells[c]);
}

inline void paintCell(QTableWidgetItem* item, const QColor& back, const QColor& fore = QColor("#1f2530"))
{
    item->setBackground(back);
    item->setForeground(fore);
}

inline void clearLayout(QLayout* layout)
{
    while (QLayoutItem* item = layout->takeAt(0)) {
        if (QWidget* w = item->widget()) { w->hide(); w->deleteLater(); }
        delete item;
    }
}

// The process that used the CPU during the last executed tick (nullptr = idle)
inline const Process* lastOnCpu(const OperatingSystem& os)
{
    if (os.getTimelineCount() == 0) return nullptr;
    const GanttEntry* e = os.getTimelineEntry(os.getTimelineCount() - 1);
    return e->getSlice().getEndTick() == os.getCurrentTick() ? e->getProcess() : nullptr;
}

inline const Process* processById(const OperatingSystem& os, int id)
{
    for (int i = 0; i < os.getProcessCount(); i++)
        if (os.getProcessAt(i)->getProcessId() == id) return os.getProcessAt(i);
    return nullptr;
}

// One sentence for one recorded backend event
inline QString describe(const OperatingSystem& os, const SimEvent& e)
{
    const Process* p = processById(os, e.processId);
    const QString who = pn(e.processId) + (p ? " " + qs(p->getName()) : QString());
    switch (e.type) {
    case EventType::ADMITTED:  return who + " arrived and joined the Ready Queue";
    case EventType::AGED:      return QString("%1 priority %2 → %3 (aging)").arg(who)
                                       .arg(e.oldPriority).arg(e.newPriority);
    case EventType::SELECTED:  return who + " was selected and left the Ready Queue";
    case EventType::PREEMPTED: return who + " was preempted";
    default:                   return who + QString(" finished; %1 KB released")
                                       .arg(p ? p->getMemoryKB() : 0);
    }
}
