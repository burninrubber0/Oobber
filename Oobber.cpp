#include <bit>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <ios>
#include <print>
#include <string>

const float gSqrt2s = std::sqrt(2.0f);

float getMultiplicand(const std::string& argData, size_t index)
{
	uint8_t rByte = 0;
	int8_t rIndex = -1;
	for (size_t i = 0; i < 3; i++)
	{
		std::string rArg = argData.substr(24 + i * 2, 2);
		rByte = std::stoul(rArg, nullptr, 16);
		if (rByte != 0)
		{
			rIndex = i;
			break;
		}
	}

	if (rByte == 0 || rIndex == index)
		return 1.0f;

	int32_t rBits = (rByte << 24) | (rByte << 16) | (rByte << 8) | rByte;
	float r = static_cast<float>(rBits) / 2147483648.0f;

	std::string wArg = argData.substr(30, 2);
	uint8_t wByte = std::stoul(wArg, nullptr, 16);
	int32_t wBits = (wByte << 24) | (wByte << 16) | (wByte << 8) | wByte;
	float w = static_cast<float>(wBits) / 2147483648.0f;

	float result = (std::pow(w, 2.0f) - std::pow(r, 2.0f)) / (std::pow(r, 2.0f) + std::pow(w, 2.0f));
	return result;
}

float getPositionExponent(const std::string& argData)
{
	std::string positionExponentArg = argData.substr(0, 4);
	uint16_t positionExponentBytes = std::stoul(positionExponentArg, nullptr, 16);
	uint32_t positionExponentBits = positionExponentBytes << 16;
	float positionExponent = std::bit_cast<float>(positionExponentBits);
	return positionExponent;
}

float getPosition(const std::string& argData, size_t index, float exponent)
{
	std::string positionArg = argData.substr(4 + index * 4, 4);
	uint16_t positionBytes = std::stoul(positionArg, nullptr, 16);
	int32_t positionBits = (positionBytes << 16) | positionBytes;
	float position = static_cast<float>(positionBits) / 2147483648 * exponent;
	return position;
}

float getScaleExponent(const std::string& argData)
{
	std::string scaleExponentArg = argData.substr(16, 2);
	uint8_t scaleExponentByte = std::stoul(scaleExponentArg, nullptr, 16);
	uint32_t scaleExponentBits = scaleExponentByte << 23;
	float scaleExponent = std::bit_cast<float>(scaleExponentBits);
	return scaleExponent;
}

float getScale(const std::string& argData, size_t index, float exponent)
{
	std::string scaleArg = argData.substr(18 + index * 2, 2);
	uint8_t scaleByte = std::stoul(scaleArg, nullptr, 16);
	uint32_t scaleBits = (scaleByte << 16) | (scaleByte << 8) | scaleByte;
	float scale = static_cast<float>(scaleBits) / 16777216.0f * exponent;
	return scale;
}

float getScaleMultiplied(const std::string& argData, size_t index, float exponent)
{
	return getScale(argData, index, exponent) * getMultiplicand(argData, index);
}

float getRotation(const std::string& argData, size_t index, float scale, bool negate = false)
{
	std::string rArg = argData.substr(24 + index * 2, 2);
	uint8_t rByte = std::stoul(rArg, nullptr, 16);
	if (rByte == 0)
		return 0.0f;
	int32_t rBits = (rByte << 24) | (rByte << 16) | (rByte << 8) | rByte;
	float r = static_cast<float>(rBits) / 2147483648.0f;

	std::string wArg = argData.substr(30, 2);
	uint8_t wByte = std::stoul(wArg, nullptr, 16);
	int32_t wBits = (wByte << 24) | (wByte << 16) | (wByte << 8) | wByte;
	float w = static_cast<float>(wBits) / 2147483648.0f;

	float result = (2.0f * r * w * scale) / (std::pow(r, 2.0f) + std::pow(w, 2.0f));
	return negate ? -result : result;
}

int checkArgs(int argc, char* argv[])
{
	if (argc != 2)
	{
		std::print("Must have a single data argument, e.g., 4100F0BDCF52973287AD0B6FFF00007E.\n");
		return 1;
	}

	std::string argData = argv[1];
	if (argData.length() != 32)
	{
		std::print("Invalid data argument: Must be exactly 16 bytes.\n");
		return 2;
	}
	if (argData.find_first_not_of("0123456789abcdefABCDEF") != std::string::npos)
	{
		std::print("Invalid data argument: Must be hexadecimal.\n");
		return 3;
	}

	return 0;
}

int main(int argc, char* argv[])
{
	int checkArgsResult = checkArgs(argc, argv);
	if (checkArgsResult != 0)
		return checkArgsResult;
	std::string argData = argv[1];

	float positionExponent = getPositionExponent(argData);
	float position[3] = {
		getPosition(argData, 0, positionExponent),
		getPosition(argData, 1, positionExponent),
		getPosition(argData, 2, positionExponent)
	};
	float scaleExponent = getScaleExponent(argData);
	float scale[3] = {
		getScale(argData, 0, scaleExponent),
		getScale(argData, 1, scaleExponent),
		getScale(argData, 2, scaleExponent)
	};
	float scaleMultiplied[3] = {
		getScaleMultiplied(argData, 0, scaleExponent),
		getScaleMultiplied(argData, 1, scaleExponent),
		getScaleMultiplied(argData, 2, scaleExponent)
	};
	float rotation[6] = {
		getRotation(argData, 0, scale[1]), // X*ScaleY (1,2)
		getRotation(argData, 0, scale[2], true), // X*ScaleZ (2,1)
		getRotation(argData, 1, scale[0], true), // Y*ScaleX (0,2)
		getRotation(argData, 1, scale[2]), // Y*ScaleZ (2,0)
		getRotation(argData, 2, scale[0]), // Z*ScaleX (0,1)
		getRotation(argData, 2, scale[1], true), // Z*ScaleY (1,0)
	};

	std::print("{:08X}       {:08X}       {:08X}       {:08X}\n"
		"{:08X}       {:08X}       {:08X}       {:08X}\n"
		"{:08X}       {:08X}       {:08X}       {:08X}\n"
		"{:08X}       {:08X}       {:08X}       {:08X}\n",
		std::bit_cast<uint32_t>(scaleMultiplied[0]), std::bit_cast<uint32_t>(rotation[4]), std::bit_cast<uint32_t>(rotation[2]), 0,
		std::bit_cast<uint32_t>(rotation[5]), std::bit_cast<uint32_t>(scaleMultiplied[1]), std::bit_cast<uint32_t>(rotation[0]), 0,
		std::bit_cast<uint32_t>(rotation[3]), std::bit_cast<uint32_t>(rotation[1]), std::bit_cast<uint32_t>(scaleMultiplied[2]), 0,
		std::bit_cast<uint32_t>(position[0]), std::bit_cast<uint32_t>(position[1]), std::bit_cast<uint32_t>(position[2]), 0x3F800000);
	std::print("-----------------------------------------------------\n");
	std::print("{:<14} {:<14} {:<14} {:<14}\n"
		"{:<14} {:<14} {:<14} {:<14}\n"
		"{:<14} {:<14} {:<14} {:<14}\n"
		"{:<14} {:<14} {:<14} {:<14}\n",
		scaleMultiplied[0], rotation[4], rotation[2], 0,
		rotation[5], scaleMultiplied[1], rotation[0], 0,
		rotation[3], rotation[1], scaleMultiplied[2], 0,
		position[0], position[1], position[2], 1);

	return 0;
}
