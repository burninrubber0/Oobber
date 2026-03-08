#include "Oobber.h"

#include <cstring>
#include <print>

Oobber::Oobber(int argc, char* argv[])
{
	result = validateArgs(argc, argv);
	if (result != 0)
		return;

	if (std::strcmp(argv[1], "h") == 0)
		help();
	else if (std::strcmp(argv[1], "u") == 0)
		unpack(argv[2]);
	else if (std::strcmp(argv[1], "p") == 0)
		pack(argv[2]);
}

void Oobber::help()
{
	std::print("Oobber - unpack and pack Criterion PackedOobb\n"
		"https://github.com/burninrubber0/Oobber\n"
		"\nUsage: Oobber mode [data]\n"
		"\nModes:\n"
		"  h\tHelp - Print help.\n"
		"  u\tUnpack - Convert a PackedOobb to a matrix.\n"
		"  \tRequired argument: the PackedOobb data as hexadecimal.\n"
		"  p\tPack - Convert a matrix to a PackedOobb. (unimplemented)\n"
		"  \tRequired argument: the matrix data as hexadecimal.\n"
		"\nExamples:\n"
		"  Oobber u 4100F0BDCF52973287AD0B6FFF00007E\n");
}

void Oobber::unpack(const char* data)
{
	PackedOobb packedOobb = PackedOobb(data);
	Matrix44 outputMatrix = packedOobb.toMatrix();
	printMatrix(outputMatrix);
}

void Oobber::pack(const char* data)
{
	std::print("Packing is not currently supported.\n");
}

int Oobber::validateArgs(int argc, char* argv[])
{
	if (argc < 2)
	{
		help();
		return 6;
	}
	
	if (argc >= 2 && std::strcmp(argv[1], "h") == 0)
		return 0;

	// Remove after packing support is implemented
	if (std::strcmp(argv[1], "p") == 0)
		return 0;

	if (std::strcmp(argv[1], "u") != 0 && std::strcmp(argv[1], "p") != 0)
	{
		std::print("Invalid mode specified.\n");
		return 2;
	}

	if (argc < 3)
	{
		std::print("Data argument required.\n\n");
		help();
		return 1;
	}
	else if (argc > 3)
	{
		std::print("Too many arguments supplied.\n\n");
		help();
		return 5;
	}

	if (std::strspn(argv[2], "0123456789abcdefABCDEF") != strlen(argv[2]))
	{
		std::print("Invalid data argument: Must be non-prefixed hexadecimal.\n");
		return 3;
	}
	
	if (std::strcmp(argv[1], "u") == 0)
	{
		if (std::strlen(argv[2]) != 32)
		{
			std::print("Invalid data argument: Must be 16 bytes.\n");
			return 4;
		}
	}
	// Uncomment after packing support is implemented
	//else if (std::strcmp(argv[1], "p") == 0)
	//{
	//	if (std::strlen(argv[2]) != 128)
	//	{
	//		std::print("Invalid data argument: Must be 64 bytes.\n");
	//		return 4;
	//	}
	//}

	return 0;
}

void Oobber::printMatrix(const Matrix44& matrix)
{
	std::print("{:08X}       {:08X}       {:08X}       {:08X}\n"
		"{:08X}       {:08X}       {:08X}       {:08X}\n"
		"{:08X}       {:08X}       {:08X}       {:08X}\n"
		"{:08X}       {:08X}       {:08X}       {:08X}\n",
		std::bit_cast<uint32_t>(matrix.xAxis[0]), std::bit_cast<uint32_t>(matrix.xAxis[1]), std::bit_cast<uint32_t>(matrix.xAxis[2]), std::bit_cast<uint32_t>(matrix.xAxis[3]),
		std::bit_cast<uint32_t>(matrix.yAxis[0]), std::bit_cast<uint32_t>(matrix.yAxis[1]), std::bit_cast<uint32_t>(matrix.yAxis[2]), std::bit_cast<uint32_t>(matrix.yAxis[3]),
		std::bit_cast<uint32_t>(matrix.zAxis[0]), std::bit_cast<uint32_t>(matrix.zAxis[1]), std::bit_cast<uint32_t>(matrix.zAxis[2]), std::bit_cast<uint32_t>(matrix.zAxis[3]),
		std::bit_cast<uint32_t>(matrix.wAxis[0]), std::bit_cast<uint32_t>(matrix.wAxis[1]), std::bit_cast<uint32_t>(matrix.wAxis[2]), std::bit_cast<uint32_t>(matrix.wAxis[3]));
	std::print("-----------------------------------------------------\n");
	std::print("{:<14} {:<14} {:<14} {:<14}\n"
		"{:<14} {:<14} {:<14} {:<14}\n"
		"{:<14} {:<14} {:<14} {:<14}\n"
		"{:<14} {:<14} {:<14} {:<14}\n",
		matrix.xAxis[0], matrix.xAxis[1], matrix.xAxis[2], matrix.xAxis[3],
		matrix.yAxis[0], matrix.yAxis[1], matrix.yAxis[2], matrix.yAxis[3],
		matrix.zAxis[0], matrix.zAxis[1], matrix.zAxis[2], matrix.zAxis[3],
		matrix.wAxis[0], matrix.wAxis[1], matrix.wAxis[2], matrix.wAxis[3]);
}

void Oobber::printPackedOobb(const PackedOobb& packedOobb)
{
	std::print("{:04X} "
		"{:04X} {:04X} {:04X} "
		"{:02X} "
		"{:02X} {:02X} {:02X} "
		"{:02X} {:02X} {:02X}\n",
		packedOobb.positionExponent,
		packedOobb.position[0], packedOobb.position[1], packedOobb.position[2],
		packedOobb.scaleExponent,
		packedOobb.scale[0], packedOobb.scale[1], packedOobb.scale[2],
		packedOobb.rotation[0], packedOobb.rotation[1], packedOobb.rotation[2], packedOobb.rotation[3]);
}
