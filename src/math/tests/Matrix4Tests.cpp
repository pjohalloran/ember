/*
 * @file Matrix4Tests.cpp
 * @author PJ O Halloran
 * @date 16/12/2026
 *
 * Tests for Matrix4 (column major), ported from gameframework's Matrix4TestSuite.
 * CI also runs these tests with EMBER_MATRIX_USE_CRAMER_INVERSE enabled.
 */

#include <catch2/catch_test_macros.hpp>

#include "math/Matrix4.h"
#include "math/Point3.h"
#include "math/Vector3.h"
#include "math/Vector4.h"

using namespace ember::core;
using namespace ember::math;

namespace
{
	Matrix4 MakeSample()
	{
		const F32 elements[16] = { 2.0f, 0.0f, 0.0f, 0.0f, 0.0f, 3.0f, 1.0f, 0.0f, 0.0f, 0.0f, 4.0f, 0.0f, 1.0f, 2.0f, 3.0f, 1.0f };
		return Matrix4( elements );
	}

	bool Near( const Vector4 &a, const Vector4 &b )
	{
		return Compare( a.X(), b.X(), 0.0001f ) && Compare( a.Y(), b.Y(), 0.0001f ) && Compare( a.Z(), b.Z(), 0.0001f ) && Compare( a.W(), b.W(), 0.0001f );
	}
} // namespace

TEST_CASE( "Matrix4 identity and zero", "[math][matrix4]" )
{
	Matrix4 m( 5.0f );
	m.LoadIdentity();
	for ( I32 i = 0; i < 16; ++i )
	{
		REQUIRE( m[i] == ( i % 5 == 0 ? 1.0f : 0.0f ) );
	}
	m.Zero();
	for ( I32 i = 0; i < 16; ++i )
	{
		REQUIRE( m[i] == 0.0f );
	}
}

TEST_CASE( "Matrix4 default constructor is identity", "[math][matrix4]" )
{
	const Matrix4 m;
	const Matrix4 valueInitialized{};
	for ( I32 i = 0; i < 16; ++i )
	{
		const F32 expected = i % 5 == 0 ? 1.0f : 0.0f;
		REQUIRE( m[i] == expected );
		REQUIRE( valueInitialized[i] == expected );
	}
	const Vector4 point( 2.0f, -3.0f, 4.0f, 1.0f );
	const Vector4 direction( 2.0f, -3.0f, 4.0f, 0.0f );
	REQUIRE( Near( m * point, point ) );
	REQUIRE( Near( m * direction, direction ) );
	const Matrix4 sample = MakeSample();
	REQUIRE( ( m * sample ) == sample );
	REQUIRE( ( sample * m ) == sample );
	REQUIRE( m.Determinant() == 1.0f );
}

TEST_CASE( "Matrix4 explicit zero construction remains available", "[math][matrix4]" )
{
	const Matrix4 zero( 0.0f );
	for ( I32 i = 0; i < 16; ++i )
	{
		REQUIRE( zero[i] == 0.0f );
		REQUIRE( ZeroMatrix[i] == 0.0f );
	}
}

TEST_CASE( "Matrix4 transpose", "[math][matrix4]" )
{
	const Matrix4 m = MakeSample();
	Matrix4 t;
	m.Transposed( t );
	for ( I32 r = 0; r < 4; ++r )
	{
		for ( I32 c = 0; c < 4; ++c )
		{
			REQUIRE( t[r * 4 + c] == m[c * 4 + r] );
		}
	}
	Matrix4 inPlace = m;
	inPlace.Transpose();
	REQUIRE( inPlace == t );
}

TEST_CASE( "Matrix4 determinant", "[math][matrix4]" )
{
	Matrix4 identity;
	identity.LoadIdentity();
	REQUIRE( Compare( identity.Determinant(), 1.0f ) );
	REQUIRE( Compare( MakeSample().Determinant(), 24.0f, 0.001f ) );
}

TEST_CASE( "Matrix4 inverse times the matrix is the identity", "[math][matrix4]" )
{
	const Matrix4 m = MakeSample();
	Matrix4 inv;
	REQUIRE( m.Inversed( inv ) );
	const Matrix4 product = m * inv;
	for ( I32 i = 0; i < 16; ++i )
	{
		REQUIRE( Compare( product[i], i % 5 == 0 ? 1.0f : 0.0f, 0.0001f ) );
	}

	Matrix4 inPlace = m;
	REQUIRE( inPlace.Inverse() );
	REQUIRE( inPlace == inv );
}

TEST_CASE( "Matrix4 with a zero determinant is not invertible", "[math][matrix4]" )
{
	Matrix4 zero;
	zero.Zero();
	Matrix4 out;
	REQUIRE_FALSE( zero.Inversed( out ) );
}

TEST_CASE( "Matrix4 multiplication", "[math][matrix4]" )
{
	Matrix4 identity;
	identity.LoadIdentity();
	const Matrix4 m = MakeSample();
	REQUIRE( ( m * identity ) == m );
	REQUIRE( ( identity * m ) == m );
	Matrix4 c = m;
	c *= identity;
	REQUIRE( c == m );
}

TEST_CASE( "Matrix4 translation moves a point but not a direction", "[math][matrix4]" )
{
	Matrix4 t;
	BuildTranslationMatrix4( Point3( 1.0f, 2.0f, 3.0f ), t );
	REQUIRE( Near( t * Vector4( 1.0f, 1.0f, 1.0f, 1.0f ), Vector4( 2.0f, 3.0f, 4.0f, 1.0f ) ) );
	REQUIRE( Near( t * Vector4( 1.0f, 1.0f, 1.0f, 0.0f ), Vector4( 1.0f, 1.0f, 1.0f, 0.0f ) ) );
}

TEST_CASE( "Matrix4 scale", "[math][matrix4]" )
{
	Matrix4 s;
	BuildScaleMatrix4( Vector3( 2.0f, 3.0f, 4.0f ), s );
	REQUIRE( Near( s * Vector4( 1.0f, 1.0f, 1.0f, 1.0f ), Vector4( 2.0f, 3.0f, 4.0f, 1.0f ) ) );
}

TEST_CASE( "Matrix4 rotations take degrees and turn counterclockwise", "[math][matrix4]" )
{
	Matrix4 r;
	BuildRotationZMatrix4( 90.0f, r );
	REQUIRE( Near( r * Vector4( 1.0f, 0.0f, 0.0f, 1.0f ), Vector4( 0.0f, 1.0f, 0.0f, 1.0f ) ) );
	BuildRotationXMatrix4( 90.0f, r );
	REQUIRE( Near( r * Vector4( 0.0f, 1.0f, 0.0f, 1.0f ), Vector4( 0.0f, 0.0f, 1.0f, 1.0f ) ) );
	BuildRotationYMatrix4( 90.0f, r );
	REQUIRE( Near( r * Vector4( 0.0f, 0.0f, 1.0f, 1.0f ), Vector4( 1.0f, 0.0f, 0.0f, 1.0f ) ) );
}

TEST_CASE( "Matrix4 arbitrary axis rotation about Z matches the Z rotation", "[math][matrix4]" )
{
	Matrix4 arbitrary;
	Matrix4 z;
	BuildRotationArbitraryMatrix4( 37.0f, Vector3( 0.0f, 0.0f, 1.0f ), arbitrary );
	BuildRotationZMatrix4( 37.0f, z );
	for ( I32 i = 0; i < 16; ++i )
	{
		REQUIRE( Compare( arbitrary[i], z[i], 0.0001f ) );
	}
}

TEST_CASE( "Matrix4 orthographic maps the box onto the cube", "[math][matrix4]" )
{
	Matrix4 ortho;
	BuildOrthographic( -2.0f, 2.0f, -4.0f, 4.0f, -11.0f, -1.0f, ortho );
	REQUIRE( Near( ortho * Vector4( -2.0f, -4.0f, -11.0f, 1.0f ), Vector4( -1.0f, -1.0f, -1.0f, 1.0f ) ) );
	REQUIRE( Near( ortho * Vector4( 2.0f, 4.0f, -1.0f, 1.0f ), Vector4( 1.0f, 1.0f, 1.0f, 1.0f ) ) );
	// Depth runs from zMin (-1) to zMax (+1). OpenGL's own glOrtho flips z (near maps to -1), so this
	// differs from it: see the report on this change.
}

TEST_CASE( "Matrix4 perspective maps the near and far planes to -1 and 1", "[math][matrix4]" )
{
	Matrix4 persp;
	BuildPerspectiveFov( 90.0f, 1.0f, 1.0f, 11.0f, persp );
	const Vector4 nearPt = persp * Vector4( 0.0f, 0.0f, -1.0f, 1.0f );
	const Vector4 farPt = persp * Vector4( 0.0f, 0.0f, -11.0f, 1.0f );
	REQUIRE( Compare( nearPt.Z() / nearPt.W(), -1.0f, 0.0001f ) );
	REQUIRE( Compare( farPt.Z() / farPt.W(), 1.0f, 0.0001f ) );
}

TEST_CASE( "Matrix4 position get and set", "[math][matrix4]" )
{
	Matrix4 m;
	m.SetPosition( Point3( 7.0f, 8.0f, 9.0f ) );
	Point3 p;
	m.GetPosition( p );
	REQUIRE( p == Point3( 7.0f, 8.0f, 9.0f ) );
}
