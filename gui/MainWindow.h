#pragma once
#include <QMainWindow>
#include <QMap>
#include "SimulationController.h"
class Desktop; class GanttChart; class QComboBox; class QLabel; class QPushButton; class QVBoxLayout;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    SimulationController* controller() { return &m_c; }
    Desktop* desktop() { return m_desktop; }
private:
    QWidget* buildTopBar();
    QWidget* buildDock();
    QWidget* buildSide();
    void showMenu();
    void refreshChrome();

    SimulationController m_c;
    Desktop* m_desktop;
    QPushButton *m_menu, *m_start, *m_pause, *m_resume, *m_step, *m_reset;
    QLabel *m_tick, *m_memory, *m_cpu, *m_states;
    QComboBox* m_scheduler;
    QVBoxLayout* m_queue;
    GanttChart* m_strip;
    QMap<QString, QPushButton*> m_dock;
};
