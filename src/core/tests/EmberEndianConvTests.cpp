/*
 * @file EmberEndianConvTests.cpp
 * @author PJ O Halloran
 * @date 23/12/2026
 */

#include <catch2/catch_test_macros.hpp>

#include "core/EmberEndianConv.h"

using namespace ember::core;

TEST_CASE( "Endian swaps reverse every byte of unsigned integers", "[core][endian]" )
{
	REQUIRE( SwapU16( 0x1234u ) == 0x3412u );
	REQUIRE( SwapU32( 0x12345678u ) == 0x78563412u );
	REQUIRE( SwapU64( 0x0123456789ABCDEFull ) == 0xEFCDAB8967452301ull );
	REQUIRE( SwapU16( 0u ) == 0u );
	REQUIRE( SwapU32( 0u ) == 0u );
	REQUIRE( SwapU64( 0ull ) == 0ull );
	REQUIRE( SwapU16( 0xFFFFu ) == 0xFFFFu );
	REQUIRE( SwapU32( 0xFFFFFFFFu ) == 0xFFFFFFFFu );
	REQUIRE( SwapU64( 0xFFFFFFFFFFFFFFFFull ) == 0xFFFFFFFFFFFFFFFFull );
	REQUIRE( SwapU16( 0x8000u ) == 0x0080u );
	REQUIRE( SwapU32( 0x80000000u ) == 0x00000080u );
	REQUIRE( SwapU64( 0x8000000000000000ull ) == 0x0000000000000080ull );
}

TEST_CASE( "Endian swaps preserve signed integer bit patterns", "[core][endian]" )
{
	REQUIRE( SwapI16( 0x1234 ) == 0x3412 );
	REQUIRE( SwapI32( 0x12345678 ) == 0x78563412 );
	const I16 i16 = std::bit_cast<I16>( U16( 0x80FFu ) );
	const I32 i32 = std::bit_cast<I32>( U32( 0x80ABCDEFu ) );
	const I64 i64 = std::bit_cast<I64>( U64( 0x80ABCDEF01234567ull ) );
	REQUIRE( std::bit_cast<U16>( SwapI16( i16 ) ) == 0xFF80u );
	REQUIRE( std::bit_cast<U32>( SwapI32( i32 ) ) == 0xEFCDAB80u );
	REQUIRE( std::bit_cast<U64>( SwapI64( i64 ) ) == 0x67452301EFCDAB80ull );
	REQUIRE( SwapI16( SwapI16( i16 ) ) == i16 );
	REQUIRE( SwapI32( SwapI32( i32 ) ) == i32 );
	REQUIRE( SwapI64( SwapI64( i64 ) ) == i64 );
	REQUIRE( SwapI16( -1 ) == -1 );
	REQUIRE( SwapI32( -1 ) == -1 );
	REQUIRE( SwapI64( -1 ) == -1 );
}

TEST_CASE( "Endian swaps reverse float bits including special values", "[core][endian]" )
{
	const U32 bits[] = { 0x3F800000u, 0x00000000u, 0x80000000u, 0x7F800000u, 0x7FC00001u };
	const U32 reversed[] = { 0x0000803Fu, 0x00000000u, 0x00000080u, 0x0000807Fu, 0x0100C07Fu };
	for ( U32 i = 0; i < 5; ++i )
	{
		const F32 value = std::bit_cast<F32>( bits[i] );
		REQUIRE( std::bit_cast<U32>( SwapF32( value ) ) == reversed[i] );
		REQUIRE( std::bit_cast<U32>( SwapF32( SwapF32( value ) ) ) == bits[i] );
	}
}

TEST_CASE( "Endian swaps reverse double bits including special values", "[core][endian]" )
{
	const U64 bits[] = { 0x3FF0000000000000ull, 0ull, 0x8000000000000000ull, 0x7FF0000000000000ull, 0x7FF8000000000001ull };
	const U64 reversed[] = { 0x000000000000F03Full, 0ull, 0x0000000000000080ull, 0x000000000000F07Full, 0x010000000000F87Full };
	for ( U32 i = 0; i < 5; ++i )
	{
		const F64 value = std::bit_cast<F64>( bits[i] );
		REQUIRE( std::bit_cast<U64>( SwapF64( value ) ) == reversed[i] );
		REQUIRE( std::bit_cast<U64>( SwapF64( SwapF64( value ) ) ) == bits[i] );
	}
}
