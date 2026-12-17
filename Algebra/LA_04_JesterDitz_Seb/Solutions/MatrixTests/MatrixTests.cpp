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
			Assert::AreEqual(matrix(1, 2), 6);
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

			Assert::AreEqual(matrixA(1, 2), 15);
			Assert::AreEqual(matrixC(1, 2), 24);
		}
		TEST_METHOD(Subtract)
		{
			Matrix3x3<int> matrixA;
			Matrix3x3<int> matrixB;
			matrixA(1, 2) = 6;
			matrixB(1, 2) = 9;
			matrixA += matrixB;
			Assert::AreEqual(matrixA(1, 2), 15);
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
