#include "Pages.h"

SystemPage::SystemPage(SimulationController* c) : Page(c)
{
    m_layout->addWidget(panel("About MiniOS", m_info = text()));
    auto* row = new QHBoxLayout;
    row->addWidget(panel("Input rules", text(
        "Name: required<br>Arrival time: 0 or more<br>Burst time: 1 to 50<br>"
        "Priority: 1 to 10 (1 is highest)<br>Memory: 16 to 512 KB")));
    row->addWidget(panel("Team", text(
        "Ahmed Samer Mahmoud Elmalky<br>Yara Mohamed Helmi<br>Hana Ahmed Abd Elmonem<br>"
        "Mohamed Ammar Mansour<br>Habiba Fadi Mohamed")));
    m_layout->addLayout(row);
    auto* buttons = new QHBoxLayout;
    auto* demo = button("Load demo workload", "loadDemo", true);
    auto* fresh = button("New workload (clear all)", "newWorkload");
    buttons->addWidget(demo);
    buttons->addWidget(fresh);
    buttons->addStretch();
    m_layout->addLayout(buttons);
    m_layout->addStretch();
    connect(demo, &QPushButton::clicked, c, &SimulationController::loadDemo);
    connect(fresh, &QPushButton::clicked, c, &SimulationController::newWorkload);
}

void SystemPage::refresh()
{
    m_info->setText(QString("MiniOS scheduling simulator<br>Total memory: %1 KB<br>"
                            "Limits: 100 processes, 10 schedulers, 1000 timeline entries")
                        .arg(os().getTotalMemory()));
}
