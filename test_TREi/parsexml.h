#ifndef PARSEXML_H
#define PARSEXML_H

#include <QString>
#include <vector>

class PARAM {
public:
    QString name;
    QString value;
    QString comment;
    QString hidden;

    PARAM(const QString& n, const QString& v, const QString& c, const QString& h)
        : name(n), value(v), comment(c), hidden(h) {}
};

class VAR {
public:
    QString size;
    QString value;
    QString name;
    QString comment;

    VAR(const QString& s, const QString& v, const QString& n, const QString& c)
        : size(s), value(v), name(n), comment(c) {}
};

class SUBBLK {
public:
    QString name;
    QString struct_name;
    QString cut_end;
    QString type;
    std::vector<VAR> vars;

    SUBBLK(const QString& n, const QString& s, const QString& ce, const QString& t)
        : name(n), struct_name(s), cut_end(ce), type(t) {}
};

class BLK {
public:
    QString num;
    QString attr;
    QString type;
    QString name;
    QString struct_name;
    std::vector<VAR> vars;
    std::vector<SUBBLK> subblks;

    BLK(const QString& n, const QString& a, const QString& t, const QString& nm, const QString& s)
        : num(n), attr(a), type(t), name(nm), struct_name(s) {}
};

class CONF {
public:
    QString test;
    QString type;
    QString name;
    QString comment;
    std::vector<PARAM> params;
    std::vector<BLK> blks;

    CONF(const QString& t, const QString& ty, const QString& nm, const QString& c)
        : test(t), type(ty), name(nm), comment(c) {}
};

class ParseXML
{
public:
    ParseXML();
    CONF doParseXML(const QString& filePath);
};
#endif // PARSEXML_H
