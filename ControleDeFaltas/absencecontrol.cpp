#include "absencecontrol.h"
#include <QDebug>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QStandardPaths>
#include <QDir>

AbsenceControl::AbsenceControl(QObject *parent) : QObject(parent)
{
    loadFromJson();
}

void AbsenceControl::addSubject(QString subjectName, int credits)
{
    Subject newSub(subjectName, credits);

    for(int i = 0; i < subjectList.size(); i++)
    {
        if(newSub.getName() == subjectList[i].getName())
        {
            qDebug() << "Matéria já cadastrada";
            return;
        }
    }

    subjectList.push_back(newSub);
    saveToJson();
    emit dataChanged();
};

void AbsenceControl::addAbsence(QString subjectName)
{
    for(int i = 0; i < subjectList.size(); i++)
    {
        if(subjectName == subjectList[i].getName())
        {
            subjectList[i].addAbsence();
            saveToJson();
            break;
        }
    }
    emit dataChanged();
};

void AbsenceControl::removeAbsence(QString subjectName)
{
    for(int i = 0; i < subjectList.size(); i++)
    {
        if(subjectName == subjectList[i].getName())
        {
            subjectList[i].removeAbsence();
            saveToJson();
            break;
        }
    }
};

int AbsenceControl::checkAbsence(QString subjectName)
{
    for(int i = 0; i < subjectList.size(); i++)
    {
        if(subjectName == subjectList[i].getName())
        {
            return subjectList[i].checkAbsence();
        }
    }
    return 0;
};

int AbsenceControl::checkLeft(QString subjectName)
{
    for(int i = 0; i < subjectList.size(); i++)
    {
        if(subjectName == subjectList[i].getName())
        {
            return subjectList[i].checkLeft();
        }
    }
    return 0;
};

bool AbsenceControl::isEmpty()
{
    return subjectList.empty();
};

void AbsenceControl::saveToJson()
{
    QString path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir dir(path);

    if(dir.exists() == false)
    {
        dir.mkpath(path);
    }
    QString filesPath = path + "/my_absences.json";

    QJsonArray jsonArr;

    for(int i = 0; i < subjectList.size();i++)
    {
        QJsonObject jsonTemp;

        jsonTemp["name"] = subjectList[i].getName();
        jsonTemp["credits"] = subjectList[i].getCredits();
        jsonTemp["currentAbsences"] = subjectList[i].checkAbsence();

        jsonArr.append(jsonTemp);
    }

    QJsonDocument doc(jsonArr);
    QFile file(filesPath);

    if(file.open(QIODevice::WriteOnly))
    {
        file.write(doc.toJson());
        file.close();
        qDebug() << "Salvo em:" << filesPath;
    }
    else
    {
        qDebug() << "Erro ao salvar arquivo";
    };
};

void AbsenceControl::loadFromJson()
{
    QString path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QString filesPath = path + "/my_absences.json";
    QFile file(filesPath);

    if(!file.open(QIODevice::ReadOnly))
    {
        qDebug() << "Nada aqui";
        return;
    }

    QByteArray saveData = file.readAll();
    file.close();

    QJsonDocument doc(QJsonDocument::fromJson(saveData));
    QJsonArray jsonArr = doc.array();
    subjectList.clear();

    for(int i = 0; i < jsonArr.size();i++)
    {
        QJsonObject jsonTemp = jsonArr[i].toObject();
        QString loadedName = jsonTemp["name"].toString();
        int loadedCredits = jsonTemp["credits"].toInt();
        int loadedAbsences = jsonTemp["currentAbsences"].toInt();

        Subject loadedSubject(loadedName,loadedCredits);

        for(int j = 0; j < loadedAbsences; j++)
        {
            loadedSubject.addAbsence();
        }

        subjectList.push_back(loadedSubject);
    }

    qDebug() <<"Carregado!";
};

void AbsenceControl:: clearAll()
{
    subjectList.clear();
    saveToJson();
}

void AbsenceControl:: removeSubject(QString subjectName)
{
    QString key = subjectName;
    for(int i = 0; i < subjectList.size(); i++)
    {
        if(key == subjectList[i].getName())
        {
            subjectList.erase(subjectList.begin() + i);
            saveToJson();
            emit dataChanged();
            return;
        }

    }
}
