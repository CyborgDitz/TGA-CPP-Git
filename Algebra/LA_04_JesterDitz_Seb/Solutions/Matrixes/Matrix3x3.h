#pragma once
#include "../Vectors/Vector3.h"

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
					myData[column][row] = aMatrix.myData[column][row];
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
					myData[column][row] += rhs.myData[column][row];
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
					toReturn.myData[column][row] += rhs.myData[column][row];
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
					myData[column][row] -= rhs.myData[column][row];
				}
			}
			return *this;
		}
		Matrix3x3<T> operator- (Matrix3x3<T> rhs)
		{
			Matrix3x3<T> toReturn = *this;
			for (size_t row = 0; row < 3; row++)
			{
				for (size_t column = 0; column < 3; column++)
				{
					toReturn.myData[column][row] -= rhs.myData[column][row];
				}
			}
			return toReturn;
		}

		Matrix3x3<T>& operator*= (T rhs)
		{
			for (size_t row = 0; row < 3; row++)
			{
				for (size_t column = 0; column < 3; column++)
				{
					myData[column][row] *= rhs;
				}
			}
		}
		Matrix3x3<T> operator* (T rhs)
		{
			Matrix3x3<T> toReturn = *this;
			for (size_t row = 0; row < 3; row++)
			{
				for (size_t column = 0; column < 3; column++)
				{
					toReturn.myData[column][row] *= rhs;
				}
			}
			return toReturn;
		}

		Matrix3x3<T> operator* (Matrix3x3<T> rhs)
		{
			Matrix3x3<T> toReturn = *this;
			for (size_t row = 0; row < 3; row++)
			{
				for (size_t column = 0; column < 3; column++)
				{
					Vector3<T> matrix1Row = GetRow(row);
					Vector3<T> matrix2Column = rhs.GetColumn(column);

					toReturn.myData[column][row] = matrix1Row.Dot(matrix2Column);
				}
			}
			return toReturn;
		}
		Matrix3x3<T>& operator*= (const Matrix3x3<T> rhs)
		{

			Matrix3x3<T> toReturn = *this;
			for (size_t row = 0; row < 3; row++)
			{
				for (size_t column = 0; column < 3; column++)
				{
					Vector3<T> matrix1Row = GetRow(row);
					Vector3<T> matrix2Column = rhs.GetColumn(column);

					toReturn.myData[column][row] = matrix1Row.Dot(matrix2Column);
				}
			}
			return toReturn;
		}


		T& operator()(const int aColumn, const int aRow)
		{
			return myData[aColumn][aRow];
		}
		const T& operator()(const int aColumn, const int aRow) const
		{
			return myData[aColumn][aRow];
		}

		Vector3<T> GetRow(size_t aRow) const
		{
			return Vector3<T>(myData[0][aRow], myData[1][aRow], myData[2][aRow]);
		}
		Vector3<T> GetColumn(size_t aColumn) const
		{
			return Vector3<T>(myData[aColumn][0], myData[aColumn][1], myData[aColumn][2]);
		}

	private:
		T myData[3][3];
	};
}
