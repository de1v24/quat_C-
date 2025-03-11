#ifndef QUAT_H
#define QUAT_H

struct vector3_t
{
	float x, y, z;
};

class Quat
{
  private:
	float a, b, c, d;
	float current_data[4];
	void update_data();

  public:
	// констукторы
	Quat();
	Quat(float a, float b, float c, float d);
	Quat(float T, bool is_radian, vector3_t axis);

	// операторы
	Quat operator+(const Quat& other) const;
	Quat& operator+=(const Quat& other);
	Quat operator-(const Quat& other) const;
	Quat& operator-=(const Quat& other);
	Quat operator*(const Quat& other) const;
	Quat& operator*=(const Quat& other);
	Quat operator*(float scalar) const;
	Quat& operator*=(float scalar);
	Quat operator*(const vector3_t& vec) const;
	Quat operator~() const;
	bool operator==(const Quat& other) const;
	bool operator!=(const Quat& other) const;
	explicit operator float() const;

	// методы
	float* data();
	void rotation_matrix(float matrix[4][4]) const;
	void matrix(float matrix[4][4]) const;
};

#endif	  // QUAT_H
