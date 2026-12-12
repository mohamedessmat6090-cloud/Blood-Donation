#include<iostream>
#include<string>
#include"../include/Stack.h"
#include"../include/Input.h"
#include"../include/Operations.h"
using namespace std;

DonationUpdate stackArr[MAX];
int top = -1;
int n = MAX;

bool isEmpty() {
	return top == -1;
}
bool isFull() {
	return top == n - 1;

}
int size() {
	return top + 1;

}
void push(DonationUpdate U) {
	if (isFull()) {
		cout << "Stack Overflow" << endl;
	}
	else {
		top++;
		stackArr[top] = U;
		cout << "Update saved: [" << U.action << "] for doner " << U.donorName << " (ID " << U.donorID << ").\n";

	}
}
void pop() {
	if (isEmpty()) {
		cout << "Stack underflow\n";
		return;
	}
	cout << "Removed latest update: [" << stackArr[top].action << "]" << " for donor " << stackArr[top].donorName << " (ID " << stackArr[top].donorID << ").\n";

	top--;
}

void peek() {
	if (isEmpty()) {
		cout << "stack is empty" << endl;
	}
	else {
		cout << "Latest update : ID " << stackArr[top].donorID << " | " << stackArr[top].donorName << " | " << stackArr[top].bloodType << " | " << stackArr[top].action << endl;
	}
}
void display() {
	if (isEmpty()) {
		cout << "stack is empty" << endl;
	}
	else {
		cout << "Recent donation updates:" << endl;
		for (int i = top; i >= 0;i--) {
			cout << " " << (top - i + 1) << " ID" << stackArr[i].donorID << " | " << stackArr[i].donorName << " | " << stackArr[i].bloodType << " | " << stackArr[i].action << endl;
		}

	}
}

void stackMenu() {
	int choice;
	do {
		cout << "\n--- Blood Donation Center: Recent Updates (Stack) ---\n";

		cout << "1.Record blood donation\n";
		cout << "2.Remove latest update\n";
		cout << "3.view latest update (peek) \n";
		cout << "4.Display all recent update \n";
		cout << "5.Check if stack is empty \n";
		cout << "6.Check if stack is full \n";
		cout << "7.Size of the stack \n";
		cout << "8.Back to main menu\n";

		choice = readInt("Enter your choice: ");

		switch (choice) {

		case 1: {
			recordDonation();
			break;
		}
		case 2:
			pop();
			break;

		case 3:
			peek();
			break;

		case 4:
			display();
			break;

		case 5:
			if (isEmpty())
				cout << "Stack is empty.\n";
			else
				cout << "stack is not empty.\n";
			break;

		case 6:
			if (isFull())
				cout << "Stack is full.\n";
			else
				cout << "stack is not full. \n";
			break;

		case 7:
			cout << "Current size of stack:" << size() << " / " << n << "\n";
			break;

		case 8:
			break;

		default:
			cout << "Invalid choice!\n";
		}
	} while (choice != 8);
}
