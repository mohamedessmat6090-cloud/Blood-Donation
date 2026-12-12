#ifndef DONOR_H
#define DONOR_H

#include<string>

struct DonorProfile {
	int donorID;
	std::string donorName;
	std::string bloodType;
	std::string screeningStatus = "Not screened";
	int donationCount = 0;
};

#endif
