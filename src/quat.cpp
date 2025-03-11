#include "quat.h"

#include <cmath>

#define PI 3.1415926f

void Quat::update_data()
{
	current_data[0] = b;
	current_data[1] = c;
	current_data[2] = d;
	current_data[3] = a;
}

// конструкторы
Quat::Quat() : a(0), b(0), c(0), d(0)
{
	update_data();	  // Обновляем массив после инициализации
}

Quat::Quat(float a, float b, float c, float d) : a(a), b(b), c(c), d(d)
{
	update_data();	  // Обновляем массив после инициализации
}

Quat::Quat(float T, bool is_radian, vector3_t axis)
{
	if (!is_radian)
	{
		T = T * PI / 180.0f;
	}
	float half_T = T / 2.0f;
	float sin_half_T = sin(half_T);
	a = cos(half_T);
	b = axis.x * sin_half_T;
	c = axis.y * sin_half_T;
	d = axis.z * sin_half_T;
	update_data();
}

// операторы
Quat Quat::operator+(const Quat& other) const
{
	return Quat(a + other.a, b + other.b, c + other.c, d + other.d);
}

Quat& Quat::operator+=(const Quat& other)
{
	a += other.a;
	b += other.b;
	c += other.c;
	d += other.d;
	update_data();
	return *this;
}

Quat Quat::operator-(const Quat& other) const
{
	return Quat(a - other.a, b - other.b, c - other.c, d - other.d);
}

Quat& Quat::operator-=(const Quat& other)
{
	a -= other.a;
	b -= other.b;
	c -= other.c;
	d -= other.d;
	update_data();
	return *this;
}

Quat Quat::operator*(const Quat& other) const
{
	return Quat(
		a * other.a - b * other.b - c * other.c - d * other.d,
		a * other.b + b * other.a + c * other.d - d * other.c,
		a * other.c - b * other.d + c * other.a + d * other.b,
		a * other.d + b * other.c - c * other.b + d * other.a);
}

Quat& Quat::operator*=(const Quat& other)
{
	*this = *this * other;
	update_data();
	return *this;
}
Quat Quat::operator*(float scalar) const
{
	return Quat(a * scalar, b * scalar, c * scalar, d * scalar);
}

Quat& Quat::operator*=(float scalar)
{
	a *= scalar;
	b *= scalar;
	c *= scalar;
	d *= scalar;
	update_data();
	return *this;
}
Quat Quat::operator*(const vector3_t& vec) const
{
	return Quat(
		-b * vec.x - c * vec.y - d * vec.z,
		a * vec.x + c * vec.z - d * vec.y,
		a * vec.y - b * vec.z + d * vec.x,
		a * vec.z + b * vec.y - c * vec.x);
}

Quat Quat::operator~() const
{
	return Quat(a, -b, -c, -d);
}

bool Quat::operator==(const Quat& other) const
{
	return a == other.a && b == other.b && c == other.c && d == other.d;
}

bool Quat::operator!=(const Quat& other) const
{
	return !(*this == other);
}

Quat::operator float() const
{
	float norm = std::sqrt(a * a + b * b + c * c + d * d);
	return norm;
}

// методы
float* Quat::data()
{
	update_data();
	return current_data;
}

void Quat::rotation_matrix(float matrix[4][4]) const
{
	matrix[0][0] = 1 - 2 * (c * c + d * d);
	matrix[0][1] = 2 * (b * c - a * d);
	matrix[0][2] = 2 * (b * d + a * c);
	matrix[0][3] = 0;

	matrix[1][0] = 2 * (b * c + a * d);
	matrix[1][1] = 1 - 2 * (b * b + d * d);
	matrix[1][2] = 2 * (c * d - a * b);
	matrix[1][3] = 0;

	matrix[2][0] = 2 * (b * d - a * c);
	matrix[2][1] = 2 * (c * d + a * b);
	matrix[2][2] = 1 - 2 * (b * b + c * c);
	matrix[2][3] = 0;

	matrix[3][0] = 0;
	matrix[3][1] = 0;
	matrix[3][2] = 0;
	matrix[3][3] = 1;
}

void Quat::matrix(float matrix[4][4]) const
{
	matrix[0][0] = a;
	matrix[0][1] = -b;
	matrix[0][2] = -c;
	matrix[0][3] = -d;

	matrix[1][0] = b;
	matrix[1][1] = a;
	matrix[1][2] = -d;
	matrix[1][3] = c;

	matrix[2][0] = c;
	matrix[2][1] = d;
	matrix[2][2] = a;
	matrix[2][3] = -b;

	matrix[3][0] = d;
	matrix[3][1] = -c;
	matrix[3][2] = b;
	matrix[3][3] = a;
}
