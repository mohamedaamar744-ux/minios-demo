// The only class that talks to OperatingSystem. Pages call it, it calls your functions,
// then emits changed() so every page redraws. It contains no scheduling logic.
#pragma once
#include <QObject>
#include <QTimer>
#include <memory>
#include "../core/OperatingSystem.h"
#include "../core/Process.h"
#include "../core/Scheduler.h"
#include "../core/PriorityScheduler.h"
#include "../core/AgingPriorityScheduler.h"
#include "../core/GanttEntry.h"

class SimulationController : public QObject
{
    Q_OBJECT
public:
    enum class Run { Stopped, Running, Paused };

    explicit SimulationController(QObject* parent = nullptr);
    const OperatingSystem& os() const { return *m_os; }
    Run runState() const { return m_run; }
    bool allFinished() const;
    bool canStep() const;

    bool addProcess(const QString& name, int arrival, int burst, int priority,
                    int memoryKB, ProcessClass cls, QString& error);
    bool createScheduler(SchedulerType type, const QString& name, bool preemptive,
                         int interval, int step, QString& error);
    bool editProcess(int id, const QString& name, int arrival, int burst, int priority,
                     int memoryKB, ProcessClass cls, QString& error);
    bool removeProcess(int id, QString& error);
    void runTicks(int ticks);
    int interval() const { return m_timer.interval(); }
    void selectScheduler(int id);
    bool compare(int firstId, int secondId, SimulationMetrics& a, SimulationMetrics& b);
    void loadDemo();

public slots:
    void start();        // also used to resume
    void pause();
    void step();
    void runToEnd();
    void reset();        // same processes, time back to 0
    void newWorkload();  // a fresh OperatingSystem (frees every process and scheduler)
    void setInterval(int ms);

signals:
    void changed();
    void message(const QString& text);

private:
    bool advance();      // one tick through runSimulation(1)
    std::unique_ptr<OperatingSystem> m_os;
    QTimer m_timer;
    Run m_run = Run::Stopped;
};
