#pragma once
#include <QApplication>
#include <QPalette>
#include <QStyleFactory>

inline void applyTheme(QApplication& app)
{
    app.setStyle(QStyleFactory::create("Fusion"));
    QPalette p = app.palette();          // light palette even if Windows uses dark mode
    const QColor text("#1f2530"), white("#ffffff"), window("#f8f9fb");
    for (auto r : {QPalette::WindowText, QPalette::Text, QPalette::ButtonText}) p.setColor(r, text);
    p.setColor(QPalette::Window, window);
    p.setColor(QPalette::Base, white);
    p.setColor(QPalette::Button, white);
    p.setColor(QPalette::Highlight, QColor("#e0f0ee"));
    p.setColor(QPalette::HighlightedText, text);
    app.setPalette(p);
    app.setStyleSheet(R"(
QWidget { font-family: "Segoe UI", "Inter", sans-serif; font-size: 13px; }
QMainWindow, QMainWindow > QWidget { background: #c5cdd6; }
#topBar { background: #222c3a; }
QMenu { background: white; border: 1px solid #9aa4b2; padding: 6px; }
QMenu::item { padding: 6px 28px; }
QMenu::item:selected { background: #e0f0ee; }
QMenu::item:disabled { color: #0f766e; padding-left: 12px; }
#topBar QLabel { color: white; background: transparent; }
#clock { font-size: 19px; font-weight: bold; padding: 0 10px; }
#dock { background: #2e3a4b; }
#dock QPushButton { background: transparent; border: none; color: #d5dbe5; padding: 11px 2px; }
#dock QPushButton:checked { background: #0f766e; color: white; }
#dock QPushButton:hover { background: #3d4b60; }
#appWindow { background: #f8f9fb; border: 1px solid #9aa4b2; border-radius: 8px; }
#titleBar { background: white; border-bottom: 1px solid #dfe3e9; font-weight: bold; }
#windowButton { border: none; background: transparent; padding: 4px 12px; }
#windowButton:hover { background: #e6e9ee; }
#desktopIcon { background: white; color: #0f766e; border: 1px solid #c3cad4; border-radius: 12px; padding: 18px; min-width: 130px; }
#panel { background: white; border: 1px solid #dfe3e9; border-radius: 8px; }
#panelTitle { font-weight: bold; }
#chip { background: white; border: 1px solid #c3cad4; border-radius: 6px; padding: 5px 8px; }
QPushButton { background: white; border: 1px solid #c3cad4; border-radius: 7px; padding: 6px 13px; }
QPushButton:hover { background: #eef2f5; }
QPushButton[primary="true"] { background: #0f766e; border-color: #0f766e; color: white; }
QPushButton:disabled, QPushButton[primary="true"]:disabled { background: #e3e6ea; border-color: #d0d5dc; color: #9098a5; }
#topBar QPushButton { background: #344154; border-color: #4a586d; color: white; }
#topBar QPushButton[primary="true"] { background: #0f766e; }
#topBar QPushButton:disabled { background: #2a3443; color: #707b8d; }
QTableWidget { gridline-color: #dfe3e9; border: 1px solid #dfe3e9; }
QHeaderView::section { background: #eceff3; color: #555e6e; border: none; padding: 6px; font-weight: bold; }
QScrollArea { border: none; }
)");
}
