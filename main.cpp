#include "Oobber.h"

#include <memory>

int main(int argc, char* argv[])
{
	auto oobber = std::make_unique<Oobber>(argc, argv);
	return oobber->result;
}
