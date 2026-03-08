#include "PackedOobb.h"

#include <bit>
#include <charconv>
#include <cmath>
#include <string>

PackedOobb::PackedOobb(const char* data)
{
	load(data);
	permute();
}

void PackedOobb::load(const char* data)
{
	std::from_chars(data, data + 4, positionExponent, 16);
	for (int i = 0; i < 3; i++)
		std::from_chars(data + 4 + i * 4, data + 4 + i * 4 + 4, position[i], 16);
	std::from_chars(data + 16, data + 18, scaleExponent, 16);
	for (int i = 0; i < 3; i++)
		std::from_chars(data + 18 + i * 2, data + 18 + i * 2 + 2, scale[i], 16);
	for (int i = 0; i < 4; i++)
		std::from_chars(data + 24 + i * 2, data + 24 + i * 2 + 2, rotation[i], 16);
}

void PackedOobb::permute()
{
	positionExponent = positionExponent << 16;
	for (int i = 0; i < 3; i++)
		position[i] = (position[i] << 16) | position[i];
	scaleExponent = scaleExponent << 24;
	for (int i = 0; i < 3; i++)
		scale[i] = (scale[i] << 16) | (scale[i] << 8) | scale[i];
	for (int i = 0; i < 4; i++)
		rotation[i] = (rotation[i] << 24) | (rotation[i] << 16) | (rotation[i] << 8) | rotation[i];
}

Matrix44 PackedOobb::toMatrix() const
{
	auto matrix = Matrix44();

	const float posExp = getPositionExponent();
	const float positions[3] = {
		getPosition(0, posExp),
		getPosition(1, posExp),
		getPosition(2, posExp)
	};

	const float scaleExp = getScaleExponent();
	const float scales[3] = {
		getScale(0, scaleExp),
		getScale(1, scaleExp),
		getScale(2, scaleExp)
	};

	const int rotationAxis = findRotationAxis();
	const float rotations[4] = {
		getRotation(0),
		getRotation(1),
		getRotation(2),
		getRotation(3)
	};
	const float sine = getSine(rotations[rotationAxis], rotations[3]);
	const float cosine = getCosine(rotations[rotationAxis], rotations[3]);

	setOutputPositions(positions[0], positions[1], positions[2], matrix);
	setOutputScales(scales[0], scales[1], scales[2], rotationAxis, cosine, matrix);
	setOutputRotation(sine, scales[0], scales[1], scales[2], rotationAxis, matrix);

	matrix.wAxis[3] = 1.0f;

	return matrix;
}

float PackedOobb::getPositionExponent() const
{
	return std::bit_cast<float>(positionExponent);
}

float PackedOobb::getPosition(const int axis, const float exponent) const
{
	return static_cast<float>(position[axis]) / 2147483648.0f * exponent;
}

float PackedOobb::getScaleExponent() const
{
	return std::bit_cast<float>(scaleExponent >> 1);
}

float PackedOobb::getScale(const int axis, const float exponent) const
{
	return static_cast<float>(scale[axis]) / 16777216.0f * exponent;
}

float PackedOobb::getRotation(const int axis) const
{
	return static_cast<float>(rotation[axis]) / 2147483648.0f;
}

int PackedOobb::findRotationAxis() const
{
	int axis = 0;
	for (int i = 0; i < 3; i++)
	{
		if (rotation[i] != 0)
		{
			axis = i;
			break;
		}
	}
	return axis;
}

float PackedOobb::getSine(const float halfAngleSine, const float halfAngleCosine) const
{
	float halfAngleTan = halfAngleSine / halfAngleCosine;
	float halfAngleTanSq = std::pow(halfAngleSine, 2.0f) / std::pow(halfAngleCosine, 2.0f);
	return (2.0f * halfAngleTan) / (1.0f + halfAngleTanSq);
}

float PackedOobb::getCosine(const float halfAngleSine, const float halfAngleCosine) const
{
	float halfAngleTanSq = std::pow(halfAngleSine, 2.0f) / std::pow(halfAngleCosine, 2.0f);
	return (1.0f - halfAngleTanSq) / (1.0f + halfAngleTanSq);
}

void PackedOobb::setOutputPositions(const float x, const float y, const float z, Matrix44& matrix) const
{
	matrix.wAxis[0] = x;
	matrix.wAxis[1] = y;
	matrix.wAxis[2] = z;
}

void PackedOobb::setOutputScales(const float x, const float y, const float z,
	const int rotationAxis, const float cosine, Matrix44& matrix) const
{
	matrix.xAxis[0] = rotationAxis == 0 ? x : x * cosine;
	matrix.yAxis[1] = rotationAxis == 1 ? y : y * cosine;
	matrix.zAxis[2] = rotationAxis == 2 ? z : z * cosine;
}

void PackedOobb::setOutputRotation(const float sine, const float scaleX, const float scaleY, const float scaleZ,
	const int rotationAxis, Matrix44& matrix) const
{
	matrix.xAxis[1] = rotationAxis == 2 ? sine * scaleX : 0.0f;
	matrix.xAxis[2] = rotationAxis == 1 ? -(sine * scaleX) : 0.0f;
	matrix.yAxis[0] = rotationAxis == 2 ? -(sine * scaleY) : 0.0f;
	matrix.yAxis[2] = rotationAxis == 0 ? sine * scaleY : 0.0f;
	matrix.zAxis[0] = rotationAxis == 1 ? sine * scaleZ : 0.0f;
	matrix.zAxis[1] = rotationAxis == 0 ? -(sine * scaleZ) : 0.0f;
}
