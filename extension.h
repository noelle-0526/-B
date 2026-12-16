#ifndef EXTENSION_H
#define EXTENSION_H
#include "study.h"

StudySession* findById(StudySession* a, int n, int targetId);
int countFinished(const StudySession* a, int n);
int totalFee(const StudySession* a, int n);
void runVectorExtension();

#endif