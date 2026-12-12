#include<iostream>
#include<string>
#include"../include/Operations.h"
#include"../include/BST.h"
#include"../include/Queue.h"
#include"../include/Stack.h"
#include"../include/Input.h"
using namespace std;

Node* findDonor(int id) {

	Node* temp = head;

	while (temp != NULL) {

		if (temp->data.donorID == id) {
			return temp;
		}

		temp = temp->next;
	}

	return NULL;
}
void addDonorToScreening() {

	int id = readPositiveId();

	BSTNode* result = bstSearch(root, id);

	if (result == NULL) {

		cout << "Donor is not registered.\n";
		return;
	}

	Node* donor = findDonor(id);

	if (donor == NULL) {

		cout << "Donor record not found.\n";
		return;
	}

	if (qContains(id)) {

		cout << "Donor is already waiting.\n";
		return;
	}

	if (qIsFull()) {

		cout << "Screening queue is full.\n";
		return;
	}

	if (donor->data.screeningStatus == "Passed") {

		cout << "Donor has already passed screening.\n";
		return;
	}

	ScreeningRequest R;

	R.donorID = result->data.donorID;
	R.donorName = result->data.donorName;
	R.bloodType = result->data.bloodType;

	enqueue(R);

	donor->data.screeningStatus = "Waiting";

	bstUpdate(donor->data);
}
void processScreening() {

	if (qIsEmpty()) {

		cout << "No donors waiting for screening.\n";
		return;
	}

	if (isFull()) {

		cout << "Update history is full.\n";
		return;
	}

	ScreeningRequest R = queueArr[front];

	Node* donor = findDonor(R.donorID);

	if (donor == NULL) {

		cout << "Donor record not found.\n";
		return;
	}

	cout << "\nScreening donor: "
		<< R.donorName << endl;

	cout << "1.Screening passed\n";
	cout << "2.Screening failed\n";

	int choice;

	do {

		choice = readInt("Enter screening result: ");

		if (choice != 1 && choice != 2) {

			cout << "Invalid choice.\n";
		}

	} while (choice != 1 && choice != 2);

	DonationUpdate U;

	U.donorID = R.donorID;
	U.donorName = R.donorName;
	U.bloodType = R.bloodType;

	if (choice == 1) {

		donor->data.screeningStatus = "Passed";

		U.action = "Screening passed";

		cout << "Donor passed screening.\n";
	}

	else {

		donor->data.screeningStatus = "Failed";

		U.action = "Screening failed";

		cout << "Donor failed screening.\n";
	}

	bstUpdate(donor->data);

	dequeue();

	push(U);
}
void recordDonation() {

	int id = readPositiveId();

	BSTNode* result = bstSearch(root, id);

	if (result == NULL) {

		cout << "Donor is not registered.\n";
		return;
	}

	Node* donor = findDonor(id);

	if (donor == NULL) {

		cout << "Donor record not found.\n";
		return;
	}

	if (donor->data.screeningStatus != "Passed") {

		cout << "Donation rejected.\n";

		cout << "Donor must pass screening first.\n";

		return;
	}

	if (isFull()) {

		cout << "Update history is full.\n";
		return;
	}

	donor->data.donationCount++;

	donor->data.screeningStatus = "Donated";

	bstUpdate(donor->data);

	DonationUpdate U;

	U.donorID = donor->data.donorID;
	U.donorName = donor->data.donorName;
	U.bloodType = donor->data.bloodType;
	U.action = "Donation recorded";

	push(U);

	cout << "Blood donation recorded successfully.\n";

	cout << "Total donations: "
		<< donor->data.donationCount << endl;
}
