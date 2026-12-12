#ifndef QUEUE_H
#define QUEUE_H

#include<string>

const int QMAX = 100;

struct ScreeningRequest {
	int donorID;
	std::string donorName;
	std::string bloodType;

};

extern ScreeningRequest queueArr[QMAX];
extern int front;
extern int rear;
extern int qn;

bool qIsEmpty();
bool qIsFull();
int qSize();
bool qContains(int id);
void enqueue(ScreeningRequest R);
void dequeue();
void qPeek();
void qGetRear();
void qDisplay();
void queueMenu();

#endif
