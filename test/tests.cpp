#include "quat.h"

#include <gtest/gtest.h>

#include <cmath>

constexpr float PI = 3.1415926f;

// Тесты для конструкторов
TEST(TestConstructor, DefaultConstructor)
{
	Quat q;
	EXPECT_FLOAT_EQ(q.data()[0], 0.0f);	   // b
	EXPECT_FLOAT_EQ(q.data()[1], 0.0f);	   // c
	EXPECT_FLOAT_EQ(q.data()[2], 0.0f);	   // d
	EXPECT_FLOAT_EQ(q.data()[3], 0.0f);	   // a
}

TEST(TestConstructor, ConstructorWithParameters)
{
	Quat q(1.0f, 2.0f, 3.0f, 4.0f);
	// float excepted_values[4] = {2.0f, 3.0f, 4.0f, 1.0f};
	// for (int i = 0; i < 4; i++)
	// {
	// 	EXPECT_FLOAT_EQ(q.data()[i], excepted_values[i]);
	// } Попытался сделать через циклы, следующие лабы будет делать так

	EXPECT_FLOAT_EQ(q.data()[0], 2.0f);
	EXPECT_FLOAT_EQ(q.data()[1], 3.0f);
	EXPECT_FLOAT_EQ(q.data()[2], 4.0f);
	EXPECT_FLOAT_EQ(q.data()[3], 1.0f);
}

TEST(TestConstructor, RotationConstructor)
{
	vector3_t axis = { 1.0f, 0.0f, 0.0f };
	Quat q(90.0f, false, axis);	   // 90 градусов вокруг оси X

	// Проверяем компоненты в порядке b, c, d, a
	EXPECT_NEAR(q.data()[0], cos(PI / 4), 1e-6);	// b
	EXPECT_NEAR(q.data()[1], 0.0f, 1e-6);			// c
	EXPECT_NEAR(q.data()[2], 0.0f, 1e-6);			// d
	EXPECT_NEAR(q.data()[3], sin(PI / 4), 1e-6);	// a
													// a
}

// Тесты для операторов
TEST(TestOperator, OperatorADD)
{
	Quat q1(1.0f, 2.0f, 3.0f, 4.0f);
	Quat q2(4.0f, 3.0f, 2.0f, 1.0f);
	Quat result = q1 + q2;

	EXPECT_FLOAT_EQ(result.data()[0], 5.0f);	// b
	EXPECT_FLOAT_EQ(result.data()[1], 5.0f);	// c
	EXPECT_FLOAT_EQ(result.data()[2], 5.0f);	// d
	EXPECT_FLOAT_EQ(result.data()[3], 5.0f);	// a
}

TEST(TestOperator, OperatorSUB)
{
	Quat q1(1.0f, 2.0f, 3.0f, 4.0f);
	Quat q2(4.0f, 3.0f, 2.0f, 1.0f);
	Quat result = q1 - q2;

	EXPECT_FLOAT_EQ(result.data()[0], -1.0f);	 // b
	EXPECT_FLOAT_EQ(result.data()[1], 1.0f);	 // c
	EXPECT_FLOAT_EQ(result.data()[2], 3.0f);	 // d
	EXPECT_FLOAT_EQ(result.data()[3], -3.0f);	 // a
}

TEST(TestOperator, OperatorMULTI)
{
	Quat q1(1.0f, 2.0f, 3.0f, 4.0f);
	Quat q2(4.0f, 3.0f, 2.0f, 1.0f);
	Quat result = q1 * q2;

	EXPECT_FLOAT_EQ(result.data()[0], 6.0f);	  // b
	EXPECT_FLOAT_EQ(result.data()[1], 24.0f);	  // c
	EXPECT_FLOAT_EQ(result.data()[2], 12.0f);	  // d
	EXPECT_FLOAT_EQ(result.data()[3], -12.0f);	  // a
}

TEST(TestOperator, ScalarMULTI)
{
	Quat q(1.0f, 2.0f, 3.0f, 4.0f);
	Quat result = q * 2.0f;

	EXPECT_FLOAT_EQ(result.data()[0], 4.0f);	// b
	EXPECT_FLOAT_EQ(result.data()[1], 6.0f);	// c
	EXPECT_FLOAT_EQ(result.data()[2], 8.0f);	// d
	EXPECT_FLOAT_EQ(result.data()[3], 2.0f);	// a
}

TEST(TestOperator, VectorMULTI)
{
	Quat q(1.0f, 2.0f, 3.0f, 4.0f);
	vector3_t vec = { 1.0f, 2.0f, 3.0f };
	Quat result = q * vec;

	EXPECT_FLOAT_EQ(result.data()[0], 2.0f);	  // b
	EXPECT_FLOAT_EQ(result.data()[1], 0.0f);	  // c
	EXPECT_FLOAT_EQ(result.data()[2], 4.0f);	  // d
	EXPECT_FLOAT_EQ(result.data()[3], -20.0f);	  // a
}

TEST(TestOperator, OperatorConjugate)
{
	Quat q(1.0f, 2.0f, 3.0f, 4.0f);
	Quat result = ~q;

	EXPECT_FLOAT_EQ(result.data()[0], -2.0f);	 // b
	EXPECT_FLOAT_EQ(result.data()[1], -3.0f);	 // c
	EXPECT_FLOAT_EQ(result.data()[2], -4.0f);	 // d
	EXPECT_FLOAT_EQ(result.data()[3], 1.0f);	 // a
}

TEST(TestOperator, OperatorEquality)
{
	Quat q1(1.0f, 2.0f, 3.0f, 4.0f);
	Quat q2(1.0f, 2.0f, 3.0f, 4.0f);
	EXPECT_TRUE(q1 == q2);
}

TEST(TestOperator, OperatorInequality)
{
	Quat q1(1.0f, 2.0f, 3.0f, 4.0f);
	Quat q2(4.0f, 3.0f, 2.0f, 1.0f);
	EXPECT_TRUE(q1 != q2);
}

TEST(TestOperator, OperatorFloatCast)
{
	Quat q(1.0f, 2.0f, 3.0f, 4.0f);
	float norm = static_cast< float >(q);
	EXPECT_FLOAT_EQ(norm, std::sqrt(1.0f + 4.0f + 9.0f + 16.0f));
}

// Тесты для методов
TEST(TestMethod, DataMethod)
{
	Quat q(1.0f, 2.0f, 3.0f, 4.0f);
	float *data = q.data();

	EXPECT_FLOAT_EQ(data[0], 2.0f);	   // b
	EXPECT_FLOAT_EQ(data[1], 3.0f);	   // c
	EXPECT_FLOAT_EQ(data[2], 4.0f);	   // d
	EXPECT_FLOAT_EQ(data[3], 1.0f);	   // a
}

TEST(TestMethod, RotationMatrixMethod)
{
	Quat q(1.0f, 0.0f, 0.0f, 0.0f);
	float matrix[4][4];
	q.rotation_matrix(matrix);

	EXPECT_FLOAT_EQ(matrix[0][0], 1.0f);
	EXPECT_FLOAT_EQ(matrix[1][1], 1.0f);
	EXPECT_FLOAT_EQ(matrix[2][2], 1.0f);
	EXPECT_FLOAT_EQ(matrix[3][3], 1.0f);
}

TEST(TestMethod, RotationMatrixMethod90_DegreesZ)
{
	vector3_t axis = { 0.0f, 0.0f, 1.0f };
	Quat q(90.0f, false, axis);

	float matrix[4][4];
	q.rotation_matrix(matrix);

	EXPECT_NEAR(matrix[0][0], 0.0f, 1e-6);
	EXPECT_NEAR(matrix[0][1], -1.0f, 1e-6);
	EXPECT_NEAR(matrix[0][2], 0.0f, 1e-6);
	EXPECT_NEAR(matrix[0][3], 0.0f, 1e-6);

	EXPECT_NEAR(matrix[1][0], 1.0f, 1e-6);
	EXPECT_NEAR(matrix[1][1], 0.0f, 1e-6);
	EXPECT_NEAR(matrix[1][2], 0.0f, 1e-6);
	EXPECT_NEAR(matrix[1][3], 0.0f, 1e-6);

	EXPECT_NEAR(matrix[2][0], 0.0f, 1e-6);
	EXPECT_NEAR(matrix[2][1], 0.0f, 1e-6);
	EXPECT_NEAR(matrix[2][2], 1.0f, 1e-6);
	EXPECT_NEAR(matrix[2][3], 0.0f, 1e-6);

	EXPECT_NEAR(matrix[3][0], 0.0f, 1e-6);
	EXPECT_NEAR(matrix[3][1], 0.0f, 1e-6);
	EXPECT_NEAR(matrix[3][2], 0.0f, 1e-6);
	EXPECT_NEAR(matrix[3][3], 1.0f, 1e-6);
}

TEST(TestMethod, RotationMatrixMethod_180DegreesX)
{
	vector3_t axis = { 1.0f, 0.0f, 0.0f };
	Quat q(180.0f, false, axis);

	float matrix[4][4];
	q.rotation_matrix(matrix);

	EXPECT_NEAR(matrix[0][0], 1.0f, 1e-6);
	EXPECT_NEAR(matrix[0][1], 0.0f, 1e-6);
	EXPECT_NEAR(matrix[0][2], 0.0f, 1e-6);
	EXPECT_NEAR(matrix[0][3], 0.0f, 1e-6);

	EXPECT_NEAR(matrix[1][0], 0.0f, 1e-6);
	EXPECT_NEAR(matrix[1][1], -1.0f, 1e-6);
	EXPECT_NEAR(matrix[1][2], 0.0f, 1e-6);
	EXPECT_NEAR(matrix[1][3], 0.0f, 1e-6);

	EXPECT_NEAR(matrix[2][0], 0.0f, 1e-6);
	EXPECT_NEAR(matrix[2][1], 0.0f, 1e-6);
	EXPECT_NEAR(matrix[2][2], -1.0f, 1e-6);
	EXPECT_NEAR(matrix[2][3], 0.0f, 1e-6);

	EXPECT_NEAR(matrix[3][0], 0.0f, 1e-6);
	EXPECT_NEAR(matrix[3][1], 0.0f, 1e-6);
	EXPECT_NEAR(matrix[3][2], 0.0f, 1e-6);
	EXPECT_NEAR(matrix[3][3], 1.0f, 1e-6);
}

TEST(TestMethod, MatrixMethod)
{
	Quat q(1.0f, 2.0f, 3.0f, 4.0f);
	float matrix[4][4];
	q.matrix(matrix);

	EXPECT_FLOAT_EQ(matrix[0][0], 1.0f);
	EXPECT_FLOAT_EQ(matrix[0][1], -2.0f);
	EXPECT_FLOAT_EQ(matrix[0][2], -3.0f);
	EXPECT_FLOAT_EQ(matrix[0][3], -4.0f);

	EXPECT_FLOAT_EQ(matrix[1][0], 2.0f);
	EXPECT_FLOAT_EQ(matrix[1][1], 1.0f);
	EXPECT_FLOAT_EQ(matrix[1][2], -4.0f);
	EXPECT_FLOAT_EQ(matrix[1][3], 3.0f);

	EXPECT_FLOAT_EQ(matrix[2][0], 3.0f);
	EXPECT_FLOAT_EQ(matrix[2][1], 4.0f);
	EXPECT_FLOAT_EQ(matrix[2][2], 1.0f);
	EXPECT_FLOAT_EQ(matrix[2][3], -2.0f);

	EXPECT_FLOAT_EQ(matrix[3][0], 4.0f);
	EXPECT_FLOAT_EQ(matrix[3][1], -3.0f);
	EXPECT_FLOAT_EQ(matrix[3][2], 2.0f);
	EXPECT_FLOAT_EQ(matrix[3][3], 1.0f);
}

int main(int argc, char **argv)
{
	testing::InitGoogleTest(&argc, argv);
	return RUN_ALL_TESTS();
}
