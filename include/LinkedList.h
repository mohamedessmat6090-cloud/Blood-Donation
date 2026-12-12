#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include"Donor.h"

struct Node {
	DonorProfile data;
	Node* next;
};

extern Node* head;

bool lIsEmpty();
int lSize();
bool lSearch(int id);
void insertAtBegin(DonorProfile D);
void insertAtEnd(DonorProfile D);
void insertAfterNode(int id, DonorProfile D);
void deleteAtBegin();
void deleteAtEnd();
void deleteNode(int id);
void lTraversal();
void lDisplay();
void searchDonor(int id);
void lSort();
void updateDonor(int id);
void clearList();
void linkedListMenu();

#endif
