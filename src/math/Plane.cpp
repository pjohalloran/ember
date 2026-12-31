/*
 * @file Plane.cpp
 * @author PJ O Halloran
 * @date 22/12/2016
 */

#include <loguru/loguru.hpp>

#include "Plane.h"

#include "Matrix4.h"

namespace ember
{
	namespace math
	{

		Plane::Plane( const Vector3 &normal, const Point3 &point ) : _normal( normal ), _d( 0.0f )
		{
			_normal.Normalize();
			RecalculateD( point );
		}

		Plane::Plane( const Point3 &pt0, const Point3 &pt1, const Point3 &pt2 ) : _normal(), _d( 0.0f )
		{
			Vector3 u, v;
			u = pt1 - pt0;
			v = pt2 - pt0;

			u.Cross( v, _normal );
			_normal.Normalize();
			RecalculateD( pt0 );
		}

		Plane &Plane::Normalize()
		{
			F32 magNormal = _normal.Magnitude();
			_normal /= magNormal;
			_d /= magNormal;
			return *this;
		}

		F32 Plane::Distance( const Point3 &pt ) const
		{
			return _normal.Dot( Vector3( pt ) ) + _d;
		}

		Plane &Plane::Transform( const Matrix4 &transformMatrix )
		{
			Plane tmp;
			Transformed( transformMatrix, tmp );
			*this = tmp;
			return *this;
		}

		void Plane::Transformed( const Matrix4 &transformMatrix, Plane &outPlane ) const
		{
			// We need to calculate the inverse, transpose of the transformation matrix to transform the plane!
			Matrix4 tmpMat;
			if ( !transformMatrix.Inversed( tmpMat ) )
			{
				LOG_F( WARNING, "Cannot transform a plane with a singular matrix" );
				outPlane = *this;
				return;
			}
			tmpMat.Transpose();

			// Create a 4 componenet vector from this plane storing the normal in XYZ and the D component in W.
			Vector4 planeVec4( _normal.X(), _normal.Y(), _normal.Z(), _d );

			// Transform the plane.
			Vector4 tPlaneVec4 = tmpMat * planeVec4;
			Vector3 normal( tPlaneVec4.X(), tPlaneVec4.Y(), tPlaneVec4.Z() );
			const F32 magnitude = normal.Magnitude();
			if ( magnitude <= 0.0f || !std::isfinite( magnitude ) || !std::isfinite( tPlaneVec4.W() ) )
			{
				LOG_F( WARNING, "Cannot transform a plane to invalid coefficients" );
				outPlane = *this;
				return;
			}

			// Store the result in the output Plane object.
			// Vector3 division treats very small divisors as zero; any positive magnitude
			// is valid here, including normals produced by a large scale.
			outPlane._normal.Set( normal.X() / magnitude, normal.Y() / magnitude, normal.Z() / magnitude );
			outPlane._d = tPlaneVec4.W() / magnitude;
		}

		void Plane::GetNearestPoint( const Point3 &pt, Point3 &nearestPlanePt ) const
		{
			F32 k = Distance( pt );
			Vector3 ptToPlaneVec = _normal * -k;
			nearestPlanePt = pt + ptToPlaneVec;
		}
	} // namespace math

} // namespace ember
