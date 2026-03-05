#ifndef SUBJECT_H
#define SUBJECT_H

#include <QString>
#include <QObject>
#include <QtQml/qqml.h>

class Subject
{
    Q_GADGET
    QML_VALUE_TYPE(Subject)

    private:
        QString name;
        int credits;
        int currentAbsences;
        int absencesLeft;
        int maxAbsences;

    public:
        Subject();
        Subject(QString n, int c);
       Q_INVOKABLE void addAbsence();
       Q_INVOKABLE void removeAbsence();
       Q_INVOKABLE int checkAbsence();
       Q_INVOKABLE int checkLeft();
       Q_INVOKABLE int getCredits();
       Q_INVOKABLE QString getName();

};

Q_DECLARE_METATYPE(Subject)

#endif // SUBJECT_H
