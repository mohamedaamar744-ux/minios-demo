#pragma once
#include <QComboBox>

// Drop-down lists did not work in the web build, so there a click moves to the next choice.
// The desktop build behaves like a normal QComboBox.
class ClickCombo : public QComboBox
{
public:
    using QComboBox::QComboBox;
#ifdef Q_OS_WASM
    void showPopup() override
    {
        if (count() == 0) return;
        setCurrentIndex((currentIndex() + 1) % count());
        emit activated(currentIndex());
    }
#endif
};
