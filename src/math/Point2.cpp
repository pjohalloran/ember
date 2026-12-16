/*
 * @file Point2.cpp
 * @author PJ O Halloran
 * @date 22/12/2016
 *
 * 2D point.
 */

#include "Point2.h"

#include "app/EmberApp.h"

namespace ember
{
	namespace math
	{
		using namespace ember::app;

		const Point2 Origin2( 0.0f, 0.0f );

		Point2 &Point2Lerp( const Point2 &a, const Point2 &b, F32 value, Point2 &outPt )
		{
			value = Clamp01( value );
			outPt.Set( Interpolate( value, a.X(), b.X() ),
					   Interpolate( value, a.Y(), b.Y() ) );
			return outPt;
		}

		Point2 &RandomPoint2( const Point2 &min, const Point2 &max, Point2 &pt, Random &rng )
		{
			pt.SetX( rng.Range( min.X(), max.X() ) );
			pt.SetY( rng.Range( min.Y(), max.Y() ) );
			return pt;
		}

		Point2 &RandomPoint2( const Point2 &min, const Point2 &max, Point2 &pt )
		{
			return RandomPoint2( min, max, pt, *Application->RNG() );
		}
	} // namespace math
} // namespace ember
