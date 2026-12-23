// Custom widgets drawn with QPainter.
#pragma once
#include <QWidget>
#include <QString>
#include <QVector>
#include "UiKit.h"

class GanttChart : public QWidget
{
public:
    // fit = squeeze the whole history into the width (used by the bottom strip)
    GanttChart(const SimulationController* c, bool fit);
    void refresh();
    void zoom(int delta);
protected:
    void paintEvent(QPaintEvent*) override;
private:
    const SimulationController* m_c;
    bool m_fit;
    int m_tickWidth = 34;
};

class BarChart : public QWidget
{
public:
    BarChart(const QString& title, const QString& unit);
    void setValues(const QString& nameA, double a, const QString& nameB, double b);
    void clear();
protected:
    void paintEvent(QPaintEvent*) override;
private:
    QString m_title, m_unit, m_nameA, m_nameB;
    double m_a = 0, m_b = 0;
    bool m_hasData = false;
};

class StateDiagram : public QWidget
{
public:
    explicit StateDiagram(const SimulationController* c);
protected:
    void paintEvent(QPaintEvent*) override;
private:
    const SimulationController* m_c;
};

class MemoryBar : public QWidget
{
public:
    explicit MemoryBar(const SimulationController* c);
protected:
    void paintEvent(QPaintEvent*) override;
private:
    const SimulationController* m_c;
};
