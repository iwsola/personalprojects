#include "subject.h"

Subject::Subject()
{
    name = "";
    credits = 0;
    currentAbsences = 0;
    maxAbsences = 0;
    absencesLeft = 0;
}

Subject::Subject(QString n, int c)
{
    name = n;
    credits = c;
    currentAbsences = 0;
    maxAbsences = 0.25 * (credits/2);
    absencesLeft = maxAbsences;

}

void Subject::addAbsence()
{
    currentAbsences ++;
    absencesLeft = maxAbsences - currentAbsences;
}

void Subject::removeAbsence()
{
    currentAbsences --;
    absencesLeft++;
};

int Subject::checkAbsence()
{
    return currentAbsences;
}

int Subject::checkLeft()
{
    return absencesLeft;
}

QString Subject::getName()
{
    return name;
}

int Subject::getCredits()
{
    return credits;
}


