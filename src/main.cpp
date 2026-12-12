#include<iostream>
#include"../include/Input.h"
#include"../include/Stack.h"
#include"../include/Queue.h"
#include"../include/LinkedList.h"
#include"../include/BST.h"
using namespace std;

int main() {
	int choice;
	do {
		cout << "\n---------- Blood Donation Center ----------\n";
		cout << "1.Recent donation updates (Stack)\n";
		cout << "2.Screening queue (Queue)\n";
		cout << "3.Donor profiles (linkes list)\n";
		cout << "4.Donor lookup by ID (BST)\n";
		cout << "5.Exit\n";

		choice = readInt("Enter your choice: ");

		switch (choice) {

		case 1:
			stackMenu();
			break;
		case 2:
			queueMenu();
			break;
		case 3:
			linkedListMenu();
			break;
		case 4:
			bstMenu();
			break;

		case 5:
			clearList();
			clearBST(root);
			root = NULL;
			cout << "Exiting program. \n";
			break;
		default:
			cout << "Invalid choice! please try again.\n";
		}
	} while (choice != 5);

	return 0;
}
