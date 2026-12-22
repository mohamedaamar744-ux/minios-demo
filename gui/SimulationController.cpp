#include "SimulationController.h"

SimulationController::SimulationController(QObject* parent)
    : QObject(parent), m_os(std::make_unique<OperatingSystem>())
{
    m_timer.setInterval(600);
    connect(&m_timer, &QTimer::timeout, this, &SimulationController::step);
}

bool SimulationController::allFinished() const
{
    for (int i = 0; i < m_os->getProcessCount(); i++)
        if (m_os->getProcessAt(i)->getState() != ProcessState::TERMINATED) return false;
    return true;
}

bool SimulationController::canStep() const
{
    return m_os->getProcessCount() > 0 && !allFinished();
}

bool SimulationController::advance()
{
    const int before = m_os->getCurrentTick();
    m_os->runSimulation(1);
    if (m_os->getCurrentTick() != before) return true;
    emit message("The simulation cannot advance: the Gantt timeline is full.");
    return false;
}

void SimulationController::step()
{
    const bool ok = canStep() && advance();
    if (!ok || allFinished()) {
        m_timer.stop();
        m_run = Run::Stopped;
    }
    emit changed();
}

void SimulationController::start()
{
    if (!canStep()) {
        emit message(m_os->getProcessCount() == 0 ? "Add at least one process first."
                                                  : "All processes have finished. Press Reset to replay.");
        return;
    }
    m_run = Run::Running;
    m_timer.start();
    emit changed();
}

void SimulationController::pause()
{
    if (m_run != Run::Running) return;
    m_timer.stop();
    m_run = Run::Paused;
    emit changed();
}

void SimulationController::runToEnd()
{
    m_timer.stop();
    m_run = Run::Stopped;
    while (canStep() && advance()) {}
    emit changed();
}

void SimulationController::reset()
{
    m_timer.stop();
    m_run = Run::Stopped;
    m_os->resetSimulation();
    emit changed();
}

void SimulationController::newWorkload()
{
    m_timer.stop();
    m_run = Run::Stopped;
    m_os = std::make_unique<OperatingSystem>();
    emit changed();
}

void SimulationController::setInterval(int ms) { m_timer.setInterval(ms); }

bool SimulationController::addProcess(const QString& name, int arrival, int burst, int priority,
                                      int memoryKB, ProcessClass cls, QString& error)
{
    std::string err;
    const bool ok = m_os->addProcess(name.trimmed().toStdString(), arrival, burst,
                                     priority, memoryKB, cls, err);
    error = QString::fromStdString(err);
    if (ok) emit changed();
    return ok;
}

bool SimulationController::createScheduler(SchedulerType type, const QString& name, bool preemptive,
                                           int interval, int step, QString& error)
{
    std::string err;
    const bool ok = m_os->createScheduler(type, name.trimmed().toStdString(), preemptive,
                                          interval, step, err);
    error = QString::fromStdString(err);
    if (ok) emit changed();
    return ok;
}

void SimulationController::selectScheduler(int id)
{
    if (m_os->selectSchedulerById(id)) emit changed();
}

bool SimulationController::compare(int firstId, int secondId,
                                   SimulationMetrics& a, SimulationMetrics& b)
{
    m_timer.stop();
    m_run = Run::Stopped;
    const bool ok = m_os->compareSchedulers(firstId, secondId, a, b);
    emit changed();
    return ok;
}

bool SimulationController::editProcess(int id, const QString& name, int arrival, int burst,
                                       int priority, int memoryKB, ProcessClass cls, QString& error)
{
    std::string err;
    const bool ok = m_os->editProcess(id, name.trimmed().toStdString(), arrival, burst,
                                      priority, memoryKB, cls, err);
    error = QString::fromStdString(err);
    if (ok) emit changed();
    return ok;
}

bool SimulationController::removeProcess(int id, QString& error)
{
    std::string err;
    const bool ok = m_os->removeProcess(id, err);
    error = QString::fromStdString(err);
    if (ok) emit changed();
    return ok;
}

void SimulationController::runTicks(int ticks)
{
    m_timer.stop();
    m_run = Run::Stopped;
    for (int i = 0; i < ticks && canStep() && advance(); i++) {}
    emit changed();
}

void SimulationController::loadDemo()
{
    newWorkload();
    QString error;
    createScheduler(SchedulerType::AGING_PRIORITY, "Aging Preemptive", true, 4, 1, error);
    struct D { const char* name; int arrival, burst, priority, memory; ProcessClass cls; };
    const D demo[] = {
        {"Editor",  0, 6, 3, 128, ProcessClass::INTERACTIVE},
        {"Backup",  1, 5, 6,  96, ProcessClass::BATCH},
        {"Browser", 2, 4, 4, 256, ProcessClass::INTERACTIVE},
        {"Indexer", 3, 3, 7, 192, ProcessClass::BATCH},
        {"Driver",  5, 2, 1,  64, ProcessClass::SYSTEM},
        {"Shell",  24, 3, 2,  32, ProcessClass::INTERACTIVE},
    };
    for (const D& d : demo)
        addProcess(d.name, d.arrival, d.burst, d.priority, d.memory, d.cls, error);
    selectScheduler(3);
}
