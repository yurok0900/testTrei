#include "parsexml.h"
#include <QXmlStreamReader>
#include <QFileDialog>
#include <QMessageBox>

ParseXML::ParseXML()
{
}

CONF ParseXML::doParseXML(const QString &filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QMessageBox::critical(nullptr,
                              QObject::tr("Error loading data file"),
                              QObject::tr("Cannot read file %1.\n")
                              .arg(filePath),
                              QMessageBox::Ok);
    }

    QXmlStreamReader xmlReader(&file);
    CONF result("", "", "", "");

    while (!xmlReader.atEnd() && !xmlReader.hasError()) {
        QXmlStreamReader::TokenType token = xmlReader.readNext();
        if (token == QXmlStreamReader::StartElement) {
            if (xmlReader.name() == "CONF") {
                // Parsing CONF attributes
                QString test = xmlReader.attributes().value("test").toString();
                QString type = xmlReader.attributes().value("type").toString();
                QString name = xmlReader.attributes().value("name").toString();
                QString comment = xmlReader.attributes().value("comment").toString();
                result = CONF(test, type, name, comment);
            } else if (xmlReader.name() == "PARAM") {
                // Parsing PARAM tags
                QString name = xmlReader.attributes().value("name").toString();
                QString value = xmlReader.attributes().value("value").toString();
                QString comment = xmlReader.attributes().value("comment").toString();
                QString hidden = xmlReader.attributes().value("hidden").toString();
                result.params.emplace_back(PARAM(name, value, comment, hidden));
            } else if (xmlReader.name() == "BLK" && (!xmlReader.attributes().value("struct_name").toString().isEmpty() ))
            {
                // Parsing BLK tags and its children

                QString num = xmlReader.attributes().value("num").toString();
                QString attr = xmlReader.attributes().value("attr").toString();
                QString type = xmlReader.attributes().value("type").toString();
                QString name = xmlReader.attributes().value("name").toString();
                QString struct_name = xmlReader.attributes().value("struct_name").toString();
                BLK blk(num, attr, type, name, struct_name);

                while (!(xmlReader.tokenType() == QXmlStreamReader::EndElement && xmlReader.name() == "BLK"))
                {
                    xmlReader.readNext();
                    if (xmlReader.isStartElement())
                    {
                        if (xmlReader.name() == "VAR")
                        {
                            // Parsing VAR tags within BLK
                            QString size = xmlReader.attributes().value("size").toString();
                            QString value = xmlReader.attributes().value("value").toString();
                            QString name = xmlReader.attributes().value("name").toString();
                            QString comment = xmlReader.attributes().value("comment").toString();
                            blk.vars.emplace_back(VAR(size, value, name, comment));
                        } else if (xmlReader.name() == "SUBBLK")
                        {
                            // Parsing SUBBLK tags within BLK
                            QString subblk_name = xmlReader.attributes().value("name").toString();
                            QString subblk_struct_name = xmlReader.attributes().value("struct_name").toString();
                            QString cut_end = xmlReader.attributes().value("cut_end").toString();
                            QString type = xmlReader.attributes().value("type").toString();
                            SUBBLK subblk(subblk_name, subblk_struct_name, cut_end, type);

                            while (!(xmlReader.tokenType() == QXmlStreamReader::EndElement && xmlReader.name() == "SUBBLK"))
                            {
                                xmlReader.readNext();
                                if(xmlReader.isStartElement())
                                {
                                    if(xmlReader.name() == "VAR")
                                    {
                                        QString size = xmlReader.attributes().value("size").toString();
                                        QString value = xmlReader.attributes().value("value").toString();
                                        QString name = xmlReader.attributes().value("name").toString();
                                        QString comment = xmlReader.attributes().value("comment").toString();
                                        subblk.vars.emplace_back(VAR(size, value, name, comment));
                                    }
                                }
                            }
                            blk.subblks.emplace_back(subblk);
                        }
                    }
                }
                result.blks.emplace_back(blk);
            }
        }
    }

    if (xmlReader.hasError())
    {
        QMessageBox::critical(nullptr,
                              QObject::tr("Error parsing data file"),
                              QObject::tr("Error read file %1:\n%2")
                              .arg(filePath, xmlReader.errorString()),
                              QMessageBox::Ok);
    }
    xmlReader.clear();
    file.close();

    return result;
}
