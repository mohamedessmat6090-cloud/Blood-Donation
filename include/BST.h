#ifndef BST_H
#define BST_H

#include"Donor.h"

struct BSTNode {
	DonorProfile data;
	BSTNode* left;
	BSTNode* right;
};

extern BSTNode* root;

BSTNode* getNode(DonorProfile D);
bool bstIsEmpty();
BSTNode* bstInsert(BSTNode* root, DonorProfile D);
BSTNode* bstSearch(BSTNode* root, int id);
void bstSearchDonor(int id);
BSTNode* bstMinimum(BSTNode* root);
BSTNode* bstMaximum(BSTNode* root);
BSTNode* bstDelete(BSTNode* root, int id);
void inorderTraversal(BSTNode* root);
void preorderTraversal(BSTNode* root);
void postorderTraversal(BSTNode* root);
void bstDisplay(BSTNode* root);
int bstSize(BSTNode* root);
int bstHeight(BSTNode* root);
void bstUpdate(DonorProfile D);
void addToBST(DonorProfile D);
void removeFromBST(int id);
void clearBST(BSTNode* root);
void bstMenu();

#endif
