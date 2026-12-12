#include<iostream>
#include<string>
#include"../include/Input.h"
using namespace std;

int readInt(const string& msg) {
	int x;
	while (true) {
		cout << msg;
		if (cin >> x) {
			string extra;
			getline(cin, extra);

			bool valid = true;

			for (int i = 0; i < extra.length(); i++) {
				if (extra[i] != ' ' && extra[i] != '\t') {
					valid = false;
					break;
				}
			}
			if (valid == true) {
				return x;
			}
			else {
				cout << "Invalid input! Please enter a whole number.\n";
				continue;
			}

		}
		cin.clear();
		cin.ignore(1000, '\n');
		cout << "Invalid input! please enter a number.\n";

	}
}
int readPositiveId() {
	int id;
	while (true) {
		id = readInt("Enter donor ID(positive number):");
		if (id > 0) return id;
		cout << "ID must be greater than 0\n";

	}
}
string readName() {
	string s;
	while (true) {
		cout << "Enter donor name:";
		getline(cin, s);
		for (int i = 0; i < s.length(); i++) {
			if (s[i] != ' ' && s[i] != '\t') {
				return s;
			}

		}

		cout << "Name cannot be empty" << endl;
	}
}
bool ValidBloodType(const string& b) {
	string t[8] = { "A+","A-","B+","B-","AB+","AB-","O+","O-" };
	for (int i = 0; i < 8;i++) {
		if (t[i] == b) return true;
	}
	return false;

}
string readBloodType() {
	string b;
	while (true) {
		cout << "Enter blood type(A+,A-,B+,B-,AB+,AB-,O+,O-):";
		getline(cin, b);
		if (ValidBloodType(b)) return b;
		cout << "Invalid blood type" << endl;
	}
}
