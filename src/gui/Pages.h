// One class per application window. Each reads from the controller in refresh().
#pragma once
#include <QWidget>
#include "UiKit.h"
#include "Widgets.h"
class QCheckBox; class QComboBox; class QLineEdit; class QScrollArea; class QSpinBox;

class Page : public QWidget
{
    Q_OBJECT
public:
    explicit Page(SimulationController* c);
public slots:
    virtual void refresh() = 0;
protected:
    const OperatingSystem& os() const { return m_c->os(); }
    SimulationController* m_c;
    QVBoxLayout* m_layout;
};

class OverviewPage : public Page
{
public:
    explicit OverviewPage(SimulationController* c);
    void refresh() override;
private:
    QLabel *m_cpu, *m_queue, *m_memory, *m_summary;
    StateDiagram* m_diagram;
};

class ProcessPage : public Page
{
public:
    explicit ProcessPage(SimulationController* c);
    void refresh() override;
private:
    void edit(int id);                // id 0 = add a new process
    void removeSelected();
    int selectedId() const;
    void showDetails();
    QLineEdit* m_search;
    QComboBox *m_state, *m_class;
    QTableWidget* m_table;
    QLabel* m_details;
    QPushButton *m_edit, *m_remove;
};

class SchedulerPage : public Page
{
public:
    explicit SchedulerPage(SimulationController* c);
    void refresh() override;
private:
    void create();
    QTableWidget *m_table, *m_why, *m_changes;
    QLabel* m_whyNote;
};

class QueuePage : public Page
{
public:
    explicit QueuePage(SimulationController* c);
    void refresh() override;
private:
    QHBoxLayout* m_chips;
    QTableWidget* m_history;
};

class CpuPage : public Page
{
public:
    explicit CpuPage(SimulationController* c);
    void refresh() override;
private:
    QLabel *m_process, *m_stats;
    GanttChart* m_chart;
    QTableWidget* m_log;
};

class MemoryPage : public Page
{
public:
    explicit MemoryPage(SimulationController* c);
    void refresh() override;
private:
    QLabel* m_total;
    MemoryBar* m_bar;
    QTableWidget* m_table;
};

class TimelinePage : public Page
{
public:
    explicit TimelinePage(SimulationController* c);
    void refresh() override;
private:
    GanttChart* m_chart;
    QTableWidget* m_table;
};

class ControlPage : public Page
{
public:
    explicit ControlPage(SimulationController* c);
    void refresh() override;
private:
    QLabel* m_last;
    QSpinBox* m_ticks;
    QTableWidget* m_log;
    QPushButton *m_start, *m_pause, *m_resume, *m_step, *m_reset, *m_run, *m_all;
};

class ComparisonPage : public Page
{
public:
    explicit ComparisonPage(SimulationController* c);
    void refresh() override;
private:
    void run();
    QComboBox *m_a, *m_b;
    QPushButton* m_run;
    QTableWidget* m_table;
    QLabel* m_note;
    BarChart* m_charts[4];
    QString m_signature;
};

class SystemPage : public Page
{
public:
    explicit SystemPage(SimulationController* c);
    void refresh() override;
private:
    QLabel* m_info;
};
