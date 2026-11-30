#pragma once
#include "StudentCode/Include/Vector2.h"
#include "StudentCode/Include/UtilityFunctions.h"

namespace CommonUtilities
{
	template <class T>
	class Line
	{
	public:
		// Default constructor: there is no line, the normal is the zero vector.
		Line() {};
		// Copy constructor.
		Line(const Line <T>& aLine)
		{
			myPoint = aLine.myPoint;
			myDirection = aLine.myDirection;
		};
		// Constructor that takes two points that define the line, the direction is aPoint1 -
		//aPoint0.
		Line(const Vector2<T>& aPoint0, const Vector2<T>& aPoint1)
		{
			InitWith2Points(aPoint0, aPoint1);
		};
		// Init the line with two points, the same as the constructor above.
		void InitWith2Points(const Vector2<T>& aPoint0, const Vector2<T>& aPoint1)
		{
			myPoint = aPoint0;
			myDirection = Vector2<T>(aPoint1 - aPoint0).GetNormalized();
		};
		// Init the line with a point and a direction.
		void InitWithPointAndDirection(const Vector2<T>& aPoint, const Vector2<T>&
			aDirection)
		{
			myPoint = aPoint;
			myDirection = aDirection;
		};
		// Returns whether a point is inside the line: it is inside when the point is on the
		// line or on the side the normal is pointing away from.
		bool IsInside(const Vector2<T>& aPosition) const
		{
			return GetNormal().Dot(aPosition - myPoint) < 0;
		};
		bool IsOutside(const Vector2<T>& aPosition) const
		{
			return GetNormal().Dot(aPosition - myPoint) > 0;
		};
		bool IsOn(const Vector2<T>& aPosition) const
		{
			return GetNormal().Dot(aPosition - myPoint) == 0;
		};
		// Returns the direction of the line.
		const Vector2<T>& GetDirection() const
		{
			return myDirection;
		};
		
		const Vector2<T>& GetNormal() const
		{
			return { -myDirection.y, myDirection.x };
		};

	private:
		Vector2<T> myPoint;
		Vector2<T> myDirection;
	};

}