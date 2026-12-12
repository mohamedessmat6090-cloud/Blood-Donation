#ifndef STACK_H
#define STACK_H

#include<string>

const int MAX = 100;

struct DonationUpdate {
	int donorID;
	std::string donorName;
	std::string bloodType;
	std::string action;

};

extern DonationUpdate stackArr[MAX];
extern int top;
extern int n;

bool isEmpty();
bool isFull();
int size();
void push(DonationUpdate U);
void pop();
void peek();
void display();
void stackMenu();

#endif
