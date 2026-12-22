#include "Widgets.h"
#include <QPainter>
#include <algorithm>

GanttChart::GanttChart(const SimulationController* c, bool fit) : m_c(c), m_fit(fit)
{
    setMinimumHeight(fit ? 80 : 130);
}

void GanttChart::zoom(int delta)
{
    m_tickWidth = std::clamp(m_tickWidth + delta, 14, 80);
    refresh();
}

void GanttChart::refresh()
{
    if (!m_fit) setMinimumWidth(40 + std::max(1, m_c->os().getCurrentTick()) * m_tickWidth);
    update();
}

void GanttChart::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    const OperatingSystem& os = m_c->os();
    const int now = os.getCurrentTick();
    if (now == 0) {
        p.setPen(QColor("#646d7d"));
        p.drawText(rect(), Qt::AlignCenter, "Press Step or Start to build the timeline.");
        return;
    }
    const double scale = m_fit ? double(width() - 40) / std::max(30, now) : m_tickWidth;
    const int top = 18, h = m_fit ? 34 : 70;
    auto x = [&](int t) { return 20 + t * scale; };
    auto block = [&](int a, int b) { return QRectF(x(a), top, (b - a) * scale - 1.5, h); };
    double lastLabel = -100;                       // avoid overlapping tick numbers
    auto label = [&](int t) {
        if (x(t) - lastLabel < 24) return;
        p.setPen(QColor("#646d7d"));
        p.drawText(QRectF(x(t) - 20, top + h + 4, 40, 16), Qt::AlignCenter, QString::number(t));
        lastLabel = x(t);
    };
    auto idle = [&](int a, int b) {
        p.fillRect(block(a, b), QBrush(QColor("#aab1bd"), Qt::BDiagPattern));
        p.setPen(QColor("#555c69"));
        p.drawText(block(a, b), Qt::AlignCenter, "Idle");
        label(a);
    };
    int end = 0;
    const Process* previous = nullptr;
    for (int i = 0; i < os.getTimelineCount(); i++) {
        const GanttEntry* e = os.getTimelineEntry(i);
        const int a = e->getSlice().getStartTick(), b = e->getSlice().getEndTick();
        const Process* proc = e->getProcess();
        if (a > end) idle(end, a);
        p.fillRect(block(a, b), processColor(proc->getProcessId()));
        p.setPen(Qt::white);
        p.drawText(block(a, b), Qt::AlignCenter, pn(proc->getProcessId()));
        if (e->getStatus() == EntryStatus::PREEMPTED)
            p.fillRect(QRectF(x(b) - 6, top, 4.5, h), QColor("#c0392b"));
        if (previous && previous != proc) {
            p.setPen(QColor("#b9732f"));
            p.drawText(QRectF(x(a) - 10, 0, 20, 16), Qt::AlignCenter, "▼");
        }
        label(a);
        previous = proc;
        end = b;
    }
    if (now > end) idle(end, now);
    label(now);
}

StateDiagram::StateDiagram(const SimulationController* c) : m_c(c) { setMinimumSize(560, 150); }

void StateDiagram::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    const OperatingSystem& os = m_c->os();
    int count[4] = {0, 0, 0, 0};
    for (int i = 0; i < os.getProcessCount(); i++)
        count[static_cast<int>(os.getProcessAt(i)->getState())]++;

    const double s = width() / 640.0 < 1.0 ? width() / 640.0 : 1.0;
    p.scale(s, s);
    auto node = [&](ProcessState st, int x, int y) {
        p.setPen(QColor("#c3cad4"));
        p.setBrush(stateColor(st));
        p.drawRoundedRect(x, y, 128, 40, 8, 8);
        p.setPen(QColor("#1f2530"));
        p.drawText(QRect(x, y, 128, 40), Qt::AlignCenter,
                   QString("%1  (%2)").arg(qs(processStateToString(st))).arg(count[static_cast<int>(st)]));
    };
    auto arrow = [&](QPointF a, QPointF b, const QString& t, QPointF at) {
        p.setPen(QPen(QColor("#646d7d"), 1.5));
        p.drawLine(a, b);
        const QLineF l(b, a);
        for (int d : {25, -25}) {
            QLineF head = l; head.setAngle(l.angle() + d); head.setLength(9);
            p.drawLine(head);
        }
        p.drawText(QRectF(at.x() - 55, at.y() - 9, 110, 18), Qt::AlignCenter, t);
    };
    arrow({134, 76}, {168, 76}, "arrived", {150, 112});
    arrow({300, 66}, {354, 66}, "dispatched", {327, 46});
    arrow({354, 88}, {300, 88}, "preempted", {327, 112});
    arrow({440, 56}, {506, 28}, "finished", {448, 30});
    node(ProcessState::NEW, 4, 56);
    node(ProcessState::READY, 170, 56);
    node(ProcessState::RUNNING, 356, 56);
    node(ProcessState::TERMINATED, 508, 4);
    p.setPen(QColor("#646d7d"));
    p.drawText(QRect(100, 128, 440, 18), Qt::AlignCenter, "Reset returns every process to NEW");
}

MemoryBar::MemoryBar(const SimulationController* c) : m_c(c) { setMinimumHeight(46); }

void MemoryBar::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    const OperatingSystem& os = m_c->os();
    p.fillRect(rect(), QColor("#e6e9ee"));
    double x = 0;
    for (int i = 0; i < os.getProcessCount(); i++) {
        const Process* proc = os.getProcessAt(i);
        if (proc->getState() == ProcessState::TERMINATED) continue;   // released
        const double w = double(width()) * proc->getMemoryKB() / os.getTotalMemory();
        p.fillRect(QRectF(x, 0, w - 1, height()), processColor(proc->getProcessId()));
        p.setPen(Qt::white);
        if (w > 34) p.drawText(QRectF(x, 0, w, height()), Qt::AlignCenter, pn(proc->getProcessId()));
        x += w;
    }
    p.setPen(QColor("#646d7d"));
    p.drawText(QRectF(x, 0, width() - x, height()), Qt::AlignCenter,
               QString("%1 KB free").arg(os.getTotalMemory() - os.getUsedMemory()));
}

BarChart::BarChart(const QString& title, const QString& unit) : m_title(title), m_unit(unit)
{
    setMinimumSize(240, 150);
}

void BarChart::setValues(const QString& nameA, double a, const QString& nameB, double b)
{
    m_nameA = nameA; m_a = a; m_nameB = nameB; m_b = b; m_hasData = true;
    update();
}

void BarChart::clear() { m_hasData = false; update(); }

void BarChart::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(Qt::NoPen);
    p.setBrush(QColor("#ffffff"));
    p.drawRoundedRect(rect(), 12, 12);
    p.setPen(QColor("#1f2530"));
    QFont f = font(); f.setBold(true); p.setFont(f);
    p.drawText(16, 26, m_title);
    p.setFont(font());
    if (!m_hasData) {
        p.setPen(QColor("#646d7d"));
        p.drawText(rect(), Qt::AlignCenter, "No results yet");
        return;
    }
    const double max = std::max({m_a, m_b, 1e-9});
    auto row = [&](int y, const QString& name, double v, const QColor& color) {
        p.setPen(QColor("#646d7d"));
        p.drawText(16, y, p.fontMetrics().elidedText(name, Qt::ElideRight, width() - 32));
        const double w = (width() - 110) * v / max;
        p.setPen(Qt::NoPen);
        p.setBrush(color);
        p.drawRoundedRect(QRectF(16, y + 8, std::max(w, 2.0), 18), 5, 5);
        p.setPen(QColor("#1f2530"));
        p.drawText(QPointF(24 + std::max(w, 2.0), y + 22), QString::number(v, 'g', 4) + m_unit);
    };
    row(54, m_nameA, m_a, QColor("#4f6bbd"));
    row(104, m_nameB, m_b, QColor("#2f8f83"));
}
