#pragma once

#include "ui_Wap7Fs.h"
#include "Wap7Configuration.h"
#include "Wap7FsServer.h"
#include "KeySwitchButton.h"

#include <QFrame>
#include <QHash>
#include <QList>
#include <QTimer>
#include <QWidget>

#include <memory>

class QAbstractButton;
class QLabel;
class QPushButton;
class Wap7PneumoPanel;
class Wap7PneumoE70Panel;
class Wap7StatusSprite;

class Wap7Fs : public QFrame
{
    Q_OBJECT

    public:
        explicit Wap7Fs(QWidget *parent = nullptr);
        void init(std::shared_ptr<Wap7Configuration const> config);

    protected:
        bool eventFilter(QObject* watched, QEvent* event) override;

    private:
        void prepareZones();
        void onLinkClicked(QAbstractButton* button);
        void setHintsVisible(bool enabled);
        void onPneumoModeToggled(bool checked);
        void setBrakeSystem(BrakeSystem system);
        void setBrakeSystemLocked(bool locked);
        QWidget *getPneumoPanel() const;
        void createPantographs();
        KeySwitchButton* addPantographView(const QStringList& frames, QPushButton* clickArea);
        static void setPantographPair(KeySwitchButton* a, KeySwitchButton* b, bool raised);
        void createBlowersAndVcb();
        void setVcbFailure(bool failure);
        void showPopup(QWidget* panel);
        void hidePopups();
        void closeFrame();
        void createServer();
        void reportStationState();
        void handleIncomingPackageFromSim(const proto::wagwap::faultstation::FaultStationIncomingMessage& msg);
        void setSwitchFromSim(QWidget* panel, const char* name, int position);

        Ui::Wap7Fs ui;
        std::shared_ptr<Wap7Configuration const> m_staticConfig;
        std::unique_ptr<Wap7FsServer> m_server;
        QRect m_frameRect;
        QList<QPushButton*> m_linkButtons;
        QList<QLabel*> m_hintLabels;
        QHash<QString, QWidget*> m_popups;
        Wap7PneumoPanel* m_ccbPanel = nullptr;
        Wap7PneumoE70Panel* m_e70Panel = nullptr;
        BrakeSystem m_brakeSystem = BrakeSystem::Ccb;
        QTimer m_reportTimer;
        KeySwitchButton* m_pantograph1[2] = {};
        KeySwitchButton* m_pantograph2[2] = {};
        // Index 0 is blower 1, index 1 is blower 2 (TSD: unit 1 is fed from HB1, unit 2 from HB2).
        Wap7StatusSprite* m_tractionMotorBlower[2] = {};
        Wap7StatusSprite* m_machineRoomBlower[2] = {};
        // One VCB drawn on both views: right view, left view.
        Wap7StatusSprite* m_vcb[2] = {};
        // The last cabinet control positions received from the simulator, by name; cleared on disconnect.
        QHash<QString, int> m_switchesFromSim;
};
