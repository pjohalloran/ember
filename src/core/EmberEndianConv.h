#pragma once
#ifndef __EMBER_ENDIAN_CONV_H
#	define __EMBER_ENDIAN_CONV_H

/*
 * @file EmberEndianConv.h
 * @author PJ O Halloran
 * @date 14/12/2016
 *
 * Utility functions for endianness conversion.
 */

#	include <bit>

#	include "EmberTypes.h"

namespace ember
{
	namespace core
	{
		inline U16 SwapU16( const U16 value )
		{
			return static_cast<U16>( ( ( value & 0x00FFu ) << 8 ) |
									 ( ( value & 0xFF00u ) >> 8 ) );
		}

		inline I16 SwapI16( const I16 value )
		{
			return std::bit_cast<I16>( SwapU16( std::bit_cast<U16>( value ) ) );
		}

		inline U32 SwapU32( const U32 value )
		{
			return ( ( value & 0x000000FFu ) << 24 ) |
				   ( ( value & 0x0000FF00u ) << 8 ) |
				   ( ( value & 0x00FF0000u ) >> 8 ) |
				   ( ( value & 0xFF000000u ) >> 24 );
		}

		inline I32 SwapI32( const I32 value )
		{
			return std::bit_cast<I32>( SwapU32( std::bit_cast<U32>( value ) ) );
		}

		inline U64 SwapU64( const U64 value )
		{
			return ( ( value & 0x00000000000000FFull ) << 56 ) |
				   ( ( value & 0x000000000000FF00ull ) << 40 ) |
				   ( ( value & 0x0000000000FF0000ull ) << 24 ) |
				   ( ( value & 0x00000000FF000000ull ) << 8 ) |
				   ( ( value & 0x000000FF00000000ull ) >> 8 ) |
				   ( ( value & 0x0000FF0000000000ull ) >> 24 ) |
				   ( ( value & 0x00FF000000000000ull ) >> 40 ) |
				   ( ( value & 0xFF00000000000000ull ) >> 56 );
		}

		inline I64 SwapI64( const I64 value )
		{
			return std::bit_cast<I64>( SwapU64( std::bit_cast<U64>( value ) ) );
		}

		inline F32 SwapF32( const F32 value )
		{
			return std::bit_cast<F32>( SwapU32( std::bit_cast<U32>( value ) ) );
		}

		inline F64 SwapF64( const F64 value )
		{
			return std::bit_cast<F64>( SwapU64( std::bit_cast<U64>( value ) ) );
		}
	} // namespace core
} // namespace ember

#endif
