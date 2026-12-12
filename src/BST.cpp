#include<iostream>
#include<string>
#include"../include/BST.h"
#include"../include/LinkedList.h"
#include"../include/Input.h"
using namespace std;

BSTNode* root = NULL;

BSTNode* getNode(DonorProfile D) {
	BSTNode* newNode = new BSTNode;

	newNode->data = D;
	newNode->left = NULL;
	newNode->right = NULL;

	return newNode;
}

bool bstIsEmpty() {
	return root == NULL;
}

BSTNode* bstInsert(BSTNode* root, DonorProfile D) {

	if (root == NULL) {
		return getNode(D);
	}

	if (D.donorID < root->data.donorID) {
		root->left = bstInsert(root->left, D);
	}

	else if (D.donorID > root->data.donorID) {
		root->right = bstInsert(root->right, D);
	}

	else {
		cout << "Donor ID already exists.\n";
	}

	return root;
}
BSTNode* bstSearch(BSTNode* root, int id) {

	if (root == NULL) {
		return NULL;
	}

	if (root->data.donorID == id) {
		return root;
	}

	if (id < root->data.donorID) {
		return bstSearch(root->left, id);
	}

	else {
		return bstSearch(root->right, id);
	}
}
void bstSearchDonor(int id) {

	BSTNode* result = bstSearch(root, id);

	if (result == NULL) {

		cout << "Donor not found.\n";
	}

	else {
		cout << "Donor found:\n";

		cout << "ID: " << result->data.donorID << endl;
		cout << "Name: " << result->data.donorName << endl;
		cout << "Blood Type: " << result->data.bloodType << endl;
		cout << "Screening Status: " << result->data.screeningStatus << endl;
		cout << "Total Donations: " << result->data.donationCount << endl;
	}
}
BSTNode* bstMinimum(BSTNode* root) {

	if (root == NULL) {
		return NULL;
	}

	BSTNode* current = root;

	while (current->left != NULL) {
		current = current->left;
	}
	return current;
}

BSTNode* bstMaximum(BSTNode* root) {

	if (root == NULL) {
		return NULL;
	}

	BSTNode* current = root;

	while (current->right != NULL) {
		current = current->right;
	}
	return current;
}

BSTNode* bstDelete(BSTNode* root, int id) {

	if (root == NULL) {
		return root;
	}

	if (id < root->data.donorID) {
		root->left = bstDelete(root->left, id);
	}

	else if (id > root->data.donorID) {
		root->right = bstDelete(root->right, id);
	}

	else {

		if (root->left == NULL) {
			BSTNode* temp = root->right;
			delete root;
			return temp;
		}

		if (root->right == NULL) {
			BSTNode* temp = root->left;
			delete root;
			return temp;
		}

		BSTNode* temp = bstMinimum(root->right);

		root->data = temp->data;

		root->right = bstDelete(
			root->right, temp->data.donorID
		);
	}
	return root;
}

void inorderTraversal(BSTNode* root) {

	if (root == NULL) {
		return;
	}

	inorderTraversal(root->left);

	cout << root->data.donorID << " ";

	inorderTraversal(root->right);
}

void preorderTraversal(BSTNode* root) {

	if (root == NULL) {
		return;
	}
	cout << root->data.donorID << " ";

	preorderTraversal(root->left);
	preorderTraversal(root->right);
}

void postorderTraversal(BSTNode* root) {

	if (root == NULL) {
		return;
	}

	postorderTraversal(root->left);
	postorderTraversal(root->right);

	cout << root->data.donorID << " ";
}

void bstDisplay(BSTNode* root) {

	if (root == NULL) {
		return;
	}

	bstDisplay(root->left);

	cout << "ID " << root->data.donorID
		<< " | " << root->data.donorName
		<< " | " << root->data.bloodType
		<< " | Status: "
		<< root->data.screeningStatus
		<< " | Donations: "
		<< root->data.donationCount
		<< endl;

	bstDisplay(root->right);
}

int bstSize(BSTNode* root) {

	if (root == NULL) {
		return 0;
	}

	return 1 + bstSize(root->left)
		+ bstSize(root->right);
}

int bstHeight(BSTNode* root) {

	if (root == NULL) {
		return -1;
	}

	int leftHeight = bstHeight(root->left);
	int rightHeight = bstHeight(root->right);

	if (leftHeight > rightHeight) {
		return leftHeight + 1;
	}

	else {
		return rightHeight + 1;
	}
}

void bstUpdate(DonorProfile D) {

	BSTNode* result = bstSearch(root, D.donorID);

	if (result != NULL) {
		result->data = D;
	}
}
void addToBST(DonorProfile D) {
	root = bstInsert(root, D);
}

void removeFromBST(int id) {
	root = bstDelete(root, id);
}
void clearBST(BSTNode* root) {

	if (root == NULL) {
		return;
	}

	clearBST(root->left);

	clearBST(root->right);

	delete root;
}

void bstMenu() {

	int choice;

	do {

		cout << "\n--- Blood Donation Center: Donor Lookup (BST) ---\n";

		cout << "1.Insert a donor\n";
		cout << "2.Delete a donor by ID\n";
		cout << "3.Search for a donor by ID\n";
		cout << "4.Display all donors\n";
		cout << "5.Inorder Traversal\n";
		cout << "6.Preorder Traversal\n";
		cout << "7.Postorder Traversal\n";
		cout << "8.Find minimum donor ID\n";
		cout << "9.Find maximum donor ID\n";
		cout << "10.Check if BST is empty\n";
		cout << "11.Size of BST\n";
		cout << "12.Height of BST\n";
		cout << "13.Update donor profile\n";
		cout << "14.Back to main menu\n";

		choice = readInt("Enter your choice: ");

		switch (choice) {

		case 1: {
			DonorProfile D;
			D.donorID = readPositiveId();
			D.donorName = readName();
			D.bloodType = readBloodType();

			insertAtEnd(D);
			break;
		}
		case 2: {
			int id = readPositiveId();
			deleteNode(id);
			break;
		}

		case 3: {
			int id = readPositiveId();
			bstSearchDonor(id);
			break;
		}
		case 4:
			if (bstIsEmpty()) {
				cout << "BST is empty.\n";
			}
			else {
				cout << "Registered donors sorted by ID:\n";
				bstDisplay(root);
			}
			break;

		case 5:
			if (bstIsEmpty()) {
				cout << "BST is empty.\n";
			}

			else {
				cout << "Inorder Traversal: ";
				inorderTraversal(root);
				cout << endl;
			}
			break;

		case 6:
			if (bstIsEmpty()) {
				cout << "BST is empty.\n";
			}
			else {
				cout << "Preorder Traversal: ";
				preorderTraversal(root);
				cout << endl;
			}
			break;

		case 7:
			if (bstIsEmpty()) {
				cout << "BST is empty.\n";
			}
			else {
				cout << "Postorder Traversal: ";
				postorderTraversal(root);
				cout << endl;
			}
			break;

		case 8: {
			BSTNode* result = bstMinimum(root);
			if (result == NULL) {
				cout << "BST is empty.\n";
			}
			else {
				cout << "Minimum Donor ID: "
					<< result->data.donorID << endl;
			}
			break;
		}
		case 9: {
			BSTNode* result = bstMaximum(root);
			if (result == NULL) {
				cout << "BST is empty.\n";
			}
			else {
				cout << "Maximum Donor ID: "
					<< result->data.donorID << endl;
			}
			break;
		}
		case 10:
			if (bstIsEmpty()) {
				cout << "BST is empty.\n";
			}
			else {
				cout << "BST is not empty.\n";
			}
			break;

		case 11:
			cout << "Current size of BST: "
				<< bstSize(root) << endl;
			break;

		case 12:
			cout << "Height of BST: "
				<< bstHeight(root) << endl;
			break;

		case 13: {
			int id = readPositiveId();
			updateDonor(id);
			break;
		}

		case 14:
			break;

		default:
			cout << "Invalid choice! Please try again.\n";
		}

	} while (choice != 14);
}
