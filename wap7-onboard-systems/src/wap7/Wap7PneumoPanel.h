#pragma once

#include "Wap7SpriteSwitch.h"

#include <QPoint>
#include <QWidget>

class Wap7Needle;

class Wap7PneumoPanel : public QWidget
{
    public:
        explicit Wap7PneumoPanel(QWidget* parent = nullptr);

        void setPressure(double value);

    private:
        Wap7SpriteSwitch* place(const char *name, const QString& sprite, const QPoint& topLeft,
                int frameCount = 2, int initial = 0);

        Wap7Needle* m_needle = nullptr;
};
