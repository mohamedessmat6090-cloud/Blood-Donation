#include<iostream>
#include<string>
#include"../include/LinkedList.h"
#include"../include/BST.h"
#include"../include/Queue.h"
#include"../include/Stack.h"
#include"../include/Input.h"
using namespace std;

Node* head = NULL;

bool lIsEmpty() {
	return head == NULL;
}

int lSize() {
	int count = 0;
	Node* temp = head;

	while (temp != NULL) {
		count++;
		temp = temp->next;
	}

	return count;
}

bool lSearch(int id) {
	Node* temp = head;

	while (temp != NULL) {
		if (temp->data.donorID == id) {
			return true;
		}

		temp = temp->next;
	}

	return false;
}

void insertAtBegin(DonorProfile D) {

	if (lSearch(D.donorID)) {
		cout << "Donor ID already exists.\n";
		return;
	}

	Node* newNode = new Node;

	newNode->data = D;
	newNode->next = head;
	head = newNode;

	addToBST(D);

	cout << "Donor added at the beginning.\n";
}

void insertAtEnd(DonorProfile D) {

	if (lSearch(D.donorID)) {
		cout << "Donor ID already exists.\n";
		return;
	}

	Node* newNode = new Node;

	newNode->data = D;
	newNode->next = NULL;

	if (head == NULL) {
		head = newNode;
	}
	else {
		Node* temp = head;

		while (temp->next != NULL) {
			temp = temp->next;
		}

		temp->next = newNode;
	}
	addToBST(D);

	cout << "Donor added at the end.\n";
}

void insertAfterNode(int id, DonorProfile D) {

	if (lSearch(D.donorID)) {
		cout << "Donor ID already exists.\n";
		return;
	}

	Node* temp = head;

	while (temp != NULL &&
		temp->data.donorID != id) {

		temp = temp->next;
	}

	if (temp == NULL) {
		cout << "Donor ID not found.\n";
		return;
	}

	Node* newNode = new Node;

	newNode->data = D;
	newNode->next = temp->next;
	temp->next = newNode;

	addToBST(D);

	cout << "Donor added successfully.\n";
}

void deleteAtBegin() {

	if (lIsEmpty()) {
		cout << "Linked List is empty.\n";
		return;
	}

	Node* temp = head;

	if (qContains(temp->data.donorID)) {
		cout << "Donor is waiting for screening.\n";
		return;
	}

	head = head->next;

	removeFromBST(temp->data.donorID);

	cout << "Deleted donor: "
		<< temp->data.donorName << endl;

	delete temp;
}

void deleteAtEnd() {

	if (lIsEmpty()) {
		cout << "Linked List is empty.\n";
		return;
	}

	if (head->next == NULL) {
		deleteAtBegin();
		return;
	}


	Node* temp = head;

	while (temp->next->next != NULL) {
		temp = temp->next;
	}

	Node* last = temp->next;

	if (qContains(last->data.donorID)) {
		cout << "Donor is waiting for screening.\n";
		return;
	}

	cout << "Deleted donor: "
		<< last->data.donorName << endl;

	removeFromBST(last->data.donorID);

	temp->next = NULL;

	delete last;
}

void deleteNode(int id) {

	if (lIsEmpty()) {
		cout << "Linked List is empty.\n";
		return;
	}

	if (head->data.donorID == id) {
		deleteAtBegin();
		return;
	}

	Node* temp = head;
	Node* prev = NULL;

	while (temp != NULL &&
		temp->data.donorID != id) {

		prev = temp;
		temp = temp->next;
	}

	if (temp == NULL) {
		cout << "Donor ID not found.\n";
		return;
	}

	if (qContains(id)) {
		cout << "Donor is waiting for screening.\n";
		return;
	}

	prev->next = temp->next;

	removeFromBST(temp->data.donorID);

	cout << "Deleted donor: "
		<< temp->data.donorName << endl;

	delete temp;
}

void lTraversal() {

	if (lIsEmpty()) {
		cout << "Linked List is empty.\n";
		return;
	}

	Node* temp = head;
	cout << "Donor IDs: ";

	while (temp != NULL) {
		cout << temp->data.donorID << " -> ";

		temp = temp->next;
	}

	cout << "NULL" << endl;
}
void lDisplay() {

	if (lIsEmpty()) {
		cout << "Linked List is empty.\n";
		return;
	}

	Node* temp = head;

	int count = 1;
	cout << "Registered Donor Profiles:\n";

	while (temp != NULL) {
		cout << count
			<< ". ID " << temp->data.donorID << " | " << temp->data.donorName << " | " << temp->data.bloodType << " | status: " << temp->data.screeningStatus
			<< " | Donations: " << temp->data.donationCount << endl;

		temp = temp->next;
		count++;
	}
}

void searchDonor(int id) {

	Node* temp = head;

	while (temp != NULL) {
		if (temp->data.donorID == id) {
			cout << "Donor found:\n";

			cout << "ID: " << temp->data.donorID << endl;

			cout << "Name: " << temp->data.donorName << endl;

			cout << "Blood Type: " << temp->data.bloodType << endl;

			cout << "Screening Status: " << temp->data.screeningStatus << endl;

			cout << "Total Donations: " << temp->data.donationCount << endl;

			return;
		}

		temp = temp->next;
	}

	cout << "Donor ID not found.\n";
}

void lSort() {

	if (lIsEmpty()) {
		cout << "Linked List is empty.\n";
		return;
	}

	Node* current = head;
	Node* index = NULL;

	DonorProfile temp;

	while (current != NULL) {

		index = current->next;

		while (index != NULL) {

			if (current->data.donorID >
				index->data.donorID) {

				temp = current->data;
				current->data = index->data;
				index->data = temp;
			}

			index = index->next;
		}

		current = current->next;
	}

	cout << "Donors sorted by ID successfully.\n";
}

void updateDonor(int id) {

	Node* temp = head;

	while (temp != NULL) {

		if (temp->data.donorID == id) {

			if (qContains(id)) {
				cout << "Donor is waiting for screening.\n";
				return;
			}
			if (isFull()) {
				cout << "Update history is full.\n";
				return;

			}
			string oldBloodType = temp->data.bloodType;
			temp->data.donorName = readName();
			temp->data.bloodType = readBloodType();

			if (oldBloodType != temp->data.bloodType && temp->data.screeningStatus == "Passed") {
				temp->data.screeningStatus = "Not screened";
			}
			bstUpdate(temp->data);

			DonationUpdate U;

			U.donorID = temp->data.donorID;
			U.donorName = temp->data.donorName;
			U.bloodType = temp->data.bloodType;
			U.action = "Donor profile updated";

			push(U);

			cout << "Donor profile updated successfully.\n";

			return;
		}

		temp = temp->next;
	}

	cout << "Donor ID not found.\n";
}

void clearList() {

	while (head != NULL) {
		Node* temp = head;
		head = head->next;
		delete temp;
	}
}

void linkedListMenu() {

	int choice;

	do {

		cout << "\n--- Blood Donation Center: Donor Profiles (Linked List) ---\n";

		cout << "1.Insert donor at beginning\n";
		cout << "2.Insert donor at end\n";
		cout << "3.Insert donor after a specific ID\n";
		cout << "4.Delete donor from beginning\n";
		cout << "5.Delete donor from end\n";
		cout << "6.Delete donor by ID\n";
		cout << "7.Display all donor profiles\n";
		cout << "8.Traverse Linked List\n";
		cout << "9.Search for a donor\n";
		cout << "10.Sort donors by ID\n";
		cout << "11.Update donor profile\n";
		cout << "12.Check if Linked List is empty\n";
		cout << "13.Size of Linked List\n";
		cout << "14.Back to main menu\n";

		choice = readInt("Enter your choice: ");

		switch (choice) {

		case 1: {

			DonorProfile D;

			D.donorID = readPositiveId();
			D.donorName = readName();
			D.bloodType = readBloodType();

			insertAtBegin(D);
			break;
		}

		case 2: {

			DonorProfile D;

			D.donorID = readPositiveId();
			D.donorName = readName();
			D.bloodType = readBloodType();

			insertAtEnd(D);

			break;
		}

		case 3: {

			int id = readInt("Enter existing donor ID: ");

			DonorProfile D;

			D.donorID = readPositiveId();
			D.donorName = readName();
			D.bloodType = readBloodType();

			insertAfterNode(id, D);

			break;
		}

		case 4:

			deleteAtBegin();
			break;

		case 5:

			deleteAtEnd();
			break;

		case 6: {

			int id = readPositiveId();

			deleteNode(id);

			break;
		}

		case 7:

			lDisplay();
			break;

		case 8:

			lTraversal();
			break;

		case 9: {

			int id = readPositiveId();

			searchDonor(id);

			break;
		}

		case 10:

			lSort();
			break;

		case 11: {

			int id = readPositiveId();

			updateDonor(id);

			break;
		}

		case 12:

			if (lIsEmpty())
				cout << "Linked List is empty.\n";
			else
				cout << "Linked List is not empty.\n";

			break;

		case 13:

			cout << "Current size of Linked List: "
				<< lSize() << endl;

			break;

		case 14:

			break;

		default:

			cout << "Invalid choice! Please try again.\n";
		}

	} while (choice != 14);
}
