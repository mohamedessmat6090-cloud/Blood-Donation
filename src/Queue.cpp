#include<iostream>
#include<string>
#include"../include/Queue.h"
#include"../include/Input.h"
#include"../include/Operations.h"
using namespace std;

ScreeningRequest queueArr[QMAX];
int front = -1;
int rear = -1;
int qn = QMAX;

bool qIsEmpty() {
	return (front == -1 || front > rear);
}
bool qIsFull() {
	return (rear - front + 1 == qn) && !qIsEmpty();
}
int qSize() {
	if (qIsEmpty())
		return 0;
	return rear - front + 1;
}

bool qContains(int id) {
	if (qIsEmpty()) return false;
	for (int i = front; i <= rear; i++) {
		if (queueArr[i].donorID == id) return true;
	}
	return false;
}
void enqueue(ScreeningRequest R) {
	if (qIsFull()) {
		cout << "Queue Overflow\n";
		return;
	}

	if (qContains(R.donorID)) {
		cout << " is already in the screening line.\n";
		return;
	}

	if (rear == qn - 1 && front > 0) {
		int count = qSize();

		for (int i = 0; i < count;i++) {
			queueArr[i] = queueArr[front + i];
		}

		front = 0;
		rear = count - 1;
	}

	if (front == -1) {
		front = 0;
	}
	rear++;

	queueArr[rear] = R;
	cout << "Doner " << R.donorName << " (ID " << R.donorID << ")" << "added to the screening line. " << "\nPosition: " << qSize() << endl;
}
void dequeue() {
	if (qIsEmpty()) {
		cout << "Queue Underflow (no donors are waiting)" << endl;
		return;
	}
	cout << "Next doner called for screening: ID " << queueArr[front].donorID << " | "
		<< queueArr[front].donorName << " | " << queueArr[front].bloodType << endl;
	front++;
	if (front > rear) {
		front = rear = -1;
	}
}
void qPeek() {
	if (qIsEmpty()) {
		cout << "Queue is empty" << endl;
	}
	else {
		cout << "Next in line : ID " << queueArr[front].donorID << " | "
			<< queueArr[front].donorName << " | " << queueArr[front].bloodType << endl;
	}
}
void qGetRear() {
	if (qIsEmpty()) {
		cout << "Queue is empty" << endl;
	}
	else {
		cout << "Last in line : ID " << queueArr[rear].donorID << " | "
			<< queueArr[rear].donorName << " | " << queueArr[rear].bloodType << endl;
	}
}
void qDisplay() {
	if (qIsEmpty()) {
		cout << "Queue is empty" << endl;
	}
	else {
		cout << "Donors awaiting screening (front -> rear):" << endl;
		for (int i = front; i <= rear; i++) {
			cout << " " << (i - front + 1) << " ID" << queueArr[i].donorID << " | "
				<< queueArr[i].donorName << " | " << queueArr[i].bloodType << endl;
		}
	}
}

void queueMenu() {
	int choice;
	do {
		cout << "\n--- Blood Donation Center: Screening Queue ---\n";

		cout << "1.Add doner to screening line \n";
		cout << "2.Call next doner for screening\n";
		cout << "3.View next doner (peek)\n";
		cout << "4.View last doner in line (rear)\n";
		cout << "5.Display the whole line\n";
		cout << "6.Check if queue is empty\n";
		cout << "7.Check if queue is full\n";
		cout << "8.Size of the queue\n";
		cout << "9.Back to main menu\n";

		choice = readInt("Enter your choice: ");

		switch (choice) {

		case 1: {
			addDonorToScreening();
			break;
		}
		case 2:
			processScreening();
			break;

		case 3:
			qPeek();
			break;

		case 4:
			qGetRear();
			break;

		case 5:
			qDisplay();
			break;

		case 6:
			if (qIsEmpty())
				cout << "Queue is empty.\n";
			else
				cout << "Queue is not empty.\n";
			break;

		case 7:
			if (qIsFull())
				cout << "Queue is full.\n";
			else
				cout << "Queue is not full.\n";
			break;

		case 8:
			cout << "Current size of queue:" << qSize() << " / " << qn << "\n";
			break;

		case 9:
			break;

		default:
			cout << "Invalid choice!\n";
		}
	} while (choice != 9);
}
