#pragma once

#include "PackedOobb.h"

class Oobber
{
	// Print help.
	void help();
	// Unpack a packed OOBB to a matrix.
	void unpack(const char* data);
	// Pack a bounding box matrix.
	void pack(const char* data);
	// Validates the arguments passed by the user.
	int validateArgs(int argc, char* argv[]);
	// Prints the bounding box matrix.
	void printMatrix(const Matrix44& matrix);
	// Prints the packed OOBB.
	void printPackedOobb(const PackedOobb& packedOobb);

public:
	Oobber(int argc, char* argv[]);
	int result = 0;
};
