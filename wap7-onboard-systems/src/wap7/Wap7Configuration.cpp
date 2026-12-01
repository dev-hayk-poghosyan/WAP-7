#include "Wap7Configuration.h"

#include "XmlIO.h"

#include <QDebug>

Wap7Configuration::Wap7Configuration(pugi::xml_node rootNode)
{
    m_fsSettings = readWindowSettings(rootNode.child("FS"));

    const QString brakeSystem = QString::fromUtf8(
        rootNode.child("FS").child("BrakeSystem").text().as_string("CCB")
    ).trimmed().toUpper();

    if (brakeSystem == QLatin1String("E70"))
    {
        m_brakeSystem = BrakeSystem::E70;
    }

    else if (brakeSystem != QLatin1String("CCB"))
    {
        qWarning() << "Unknown BrakeSystem" << brakeSystem << "in config, using CCB";
    }
}

const Wap7Configuration::WindowSettings&
Wap7Configuration::fsSettings() const
{
    return m_fsSettings;
}

BrakeSystem
Wap7Configuration::brakeSystem() const
{
    return m_brakeSystem;
}

Wap7Configuration::WindowSettings
Wap7Configuration::readWindowSettings(pugi::xml_node node) const
{
    auto geometryNode = node.child("Geometry");
    return WindowSettings{ QPoint{
            geometryNode.attribute("left").as_int(0),
            geometryNode.attribute("top").as_int(0)},
        node.child("Debug").text().as_bool(),
        node.child("TopMost").text().as_bool(),
        node.child("Network").child("BindAddr").text().as_string(),
    };
}

std::shared_ptr<Wap7Configuration const>
loadWap7Configuration(QString const& xmlFilePath)
{
    qDebug() << "Loading a config file from" << xmlFilePath;

    pugi::xml_document doc = XmlIO::loadXML(xmlFilePath);
    return std::make_shared<Wap7Configuration const>(doc.first_child());
}
