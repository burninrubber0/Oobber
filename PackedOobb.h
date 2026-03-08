#pragma once

#include "Matrix44.h"

#include <cstdint>

struct PackedOobb
{
	uint32_t positionExponent = 0;
	int32_t position[3] = {};
	uint32_t scaleExponent = 0;
	uint32_t scale[3] = {};
	int32_t rotation[4] = {};

	// Constructs a packed OOBB from a bounding box matrix.
	PackedOobb(const char* data);

	// Splits and converts the input data into its component fields.
	void load(const char* data);
	// Permutes the data into the initial values used for calculation.
	void permute();

	// Unpacks the bounding box into a matrix and outputs the data.
	Matrix44 toMatrix() const;

	// Converts the position exponent to its real value.
	float getPositionExponent() const;
	// Converts a position to its real value.
	float getPosition(const int axis, const float exponent) const;

	// Converts the scale exponent to its real value.
	float getScaleExponent() const;
	// Converts a scale to its real value.
	float getScale(const int axis, const float exponent) const;

	// Converts rotation to its real value.
	float getRotation(const int axis) const;
	// Determines which axis is rotated about and returns its index.
	int findRotationAxis() const;
	// Calculates the sine of an angle using the half-angle sine/cosine.
	float getSine(const float halfAngleSine, const float halfAngleCosine) const;
	// Calculates the cosine of an angle using the half-angle tangent.
	float getCosine(const float halfAngleSine, const float halfAngleCosine) const;

	// Sets the position fields in the output matrix.
	void setOutputPositions(const float x, const float y, const float z, Matrix44& matrix) const;
	// Sets the scale fields in the output matrix.
	void setOutputScales(const float x, const float y, const float z,
		const int rotationAxis, const float cosine, Matrix44& matrix) const;
	// Sets the rotation fields in the output matrix.
	void setOutputRotation(const float sine, const float scaleX, const float scaleY, const float scaleZ,
		const int rotationAxis, Matrix44& matrix) const;
};
