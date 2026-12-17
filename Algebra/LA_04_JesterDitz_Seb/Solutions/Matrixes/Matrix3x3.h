#pragma once
namespace CommonUtilities
{
	template<typename T>
	class Matrix3x3
	{
	public:
		//// Creates the identity matrix.
		//Matrix3x3<T>();
		//// Copy Constructor.
		//Matrix3x3<T>(const Matrix3x3<T>& aMatrix) = default;
		//Assignment operator (compiler generated)
		Matrix3x3<T>& operator=(const Matrix3x3<T>& aMatrix)
		{
			for (size_t row = 0; row < 3; row++)
			{
				for (size_t column = 0; column < 3; column++)
				{
					myData[row][column] = aMatrix.myData[row][column];
				}
			}
			return *this;
		}
		//// Copies the top left 3x3 part of the Matrix4x4.
		//Matrix3x3<T>(const Matrix4x4<T>& aMatrix);
		//// () operator for accessing element (row, column) for read/write or read,
		////respectively.
		//// Creates a transposed copy of the matrix.
		//Matrix3x3<T> GetTranspose() const;
		//// Static functions for creating rotation matrices.
		//static Matrix3x3<T> CreateRotationAroundX(const T aAngleInRadians);
		//static Matrix3x3<T> CreateRotationAroundY(const T aAngleInRadians);
		//static Matrix3x3<T> CreateRotationAroundZ(const T aAngleInRadians);

		Matrix3x3<T>& operator+= (Matrix3x3<T> rhs)
		{
			for (size_t row = 0; row < 3; row++)
			{
				for (size_t column = 0; column < 3; column++)
				{
					myData[row][column] += rhs.myData[row][column];
				}
			}
			return *this;
		}
		Matrix3x3<T> operator+ (Matrix3x3<T> rhs)
		{
			Matrix3x3<T> toReturn = *this;
			for (size_t row = 0; row < 3; row++)
			{
				for (size_t column = 0; column < 3; column++)
				{
					toReturn.myData[row][column] += rhs.myData[row][column];
				}
			}
			return toReturn;
		}
		Matrix3x3<T>& operator-= (Matrix3x3<T> rhs)
		{
			for (size_t row = 0; row < 3; row++)
			{
				for (size_t column = 0; column < 3; column++)
				{
					myData[row][column] -= rhs.myData[row][column];
				}
			}
			return *this;
		}
		Matrix3x3<T>& operator- (Matrix3x3<T> rhs)
		{
			Matrix3x3<T> toReturn = *this;
			for (size_t row = 0; row < 3; row++)
			{
				for (size_t column = 0; column < 3; column++)
				{
					toReturn.myData[row][column] -= rhs.myData[row][column];
				}
			}
			return toReturn;
		}

		T& operator()(const int aRow, const int aColumn)
		{
			return myData[aRow][aColumn];
		}
		const T& operator()(const int aRow, const int aColumn) const
		{
			return myData[aRow][aColumn];
		}

	private:
		T myData[3][3];
	};
}
