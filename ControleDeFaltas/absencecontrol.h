#ifndef ABSENCECONTROL_H
#define ABSENCECONTROL_H

#include <QObject>
#include <QString>
#include <vector>
#include "subject.h"
#include <QtQml/qqml.h>

#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QStandardPaths>
#include <QDir>

using namespace std;

class AbsenceControl : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_NAMED_ELEMENT(Controller)

private:
    vector<Subject> subjectList;
    void saveToJson();
    void loadFromJson();

signals:
    void dataChanged();

public:
    explicit AbsenceControl(QObject *parent = nullptr);

    Q_INVOKABLE QVariantList getSubjects()
    {
        QVariantList list;
        for(int i = 0; i < subjectList.size(); i++)
        {
            list.append(QVariant::fromValue(subjectList[i]));
        }

        return list;
    }

    Q_INVOKABLE void addSubject(QString subjectName, int credits);
    Q_INVOKABLE void addAbsence(QString subjectName);
    Q_INVOKABLE void removeAbsence(QString subjectName);
    Q_INVOKABLE int checkAbsence(QString subjectName);
    Q_INVOKABLE int checkLeft(QString subjectName);
    Q_INVOKABLE bool isEmpty();
    Q_INVOKABLE void clearAll();
    Q_INVOKABLE void removeSubject(QString subjectName);

};

#endif
