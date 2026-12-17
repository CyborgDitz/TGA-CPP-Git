#include "pch.h"
#include "CppUnitTest.h"
#include "../Matrixes/Matrix3x3.h"
//#include "../Matrixes/Matrix4x4.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

using namespace CommonUtilities;

namespace MatrixTests
{
	TEST_CLASS(Matrix3x3Tests)
	{
	public:
		TEST_METHOD(Access)
		{
			Matrix3x3<int> matrix;
			matrix(1, 2) = 6;
			Assert::AreEqual(6, matrix(1, 2));
		}
		TEST_METHOD(Add)
		{
			Matrix3x3<int> matrixA;
			Matrix3x3<int> matrixB;
			matrixA(1, 2) = 6;
			matrixB(1, 2) = 9;
			matrixA += matrixB;

			Matrix3x3<int> matrixC;
			matrixC = matrixA + matrixB;

			Assert::AreEqual(15, matrixA(1, 2));
			Assert::AreEqual(24,matrixC(1, 2));
		}
		TEST_METHOD(Subtract)
		{
			Matrix3x3<int> matrixA;
			Matrix3x3<int> matrixB;
			matrixA(1, 2) = 6;
			matrixB(1, 2) = 9;
			matrixA += matrixB;
			Assert::AreEqual(15, matrixA(1, 2));
		}
		TEST_METHOD(Multiply)
		{
			Matrix3x3<int> matrixA;
			Matrix3x3<int> matrixB;

			for (int row = 0; row < 3; row++)
			{
				for (int column = 0; column < 3; column++)
				{
					matrixA(row, column) = row + column * 3;
					matrixB(row, column) = 2;
				}
			}

			Matrix3x3<int> matrixC = matrixA * matrixB;
			matrixB *= matrixA;

			for (int row = 0; row < 3; row++)
			{
				for (int column = 0; column < 3; column++)
				{
					Vector3<int> matrix1Row = matrixA.GetRow(row);
					Vector3<int> value2Row = Vector3<int>(2,2,2);
					Assert::AreEqual(matrix1Row.Dot(value2Row), matrixC(column, row));
					Assert::AreEqual(matrix1Row.Dot(value2Row), matrixB(column, row));
				}
			}
		}
		TEST_METHOD(MultiplyVector)
		{

		}
		TEST_METHOD(Compare)
		{

		}
		TEST_METHOD(Assign)
		{

		}
		TEST_METHOD(Copy)
		{

		}
		TEST_METHOD(Copy4x4)
		{

		}
		TEST_METHOD(Rotation)
		{

		}
	};
	TEST_CLASS(Matrix4x4Tests)
	{
	public:
		TEST_METHOD(Access)
		{

		}
		TEST_METHOD(Add)
		{

		}
		TEST_METHOD(Subtract)
		{

		}
		TEST_METHOD(Multiply)
		{

		}
		TEST_METHOD(MultiplyVector)
		{

		}
		TEST_METHOD(Compare)
		{

		}
		TEST_METHOD(Assign)
		{

		}
		TEST_METHOD(Copy)
		{

		}
		TEST_METHOD(Rotation)
		{

		}
	};
}
