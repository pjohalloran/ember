#pragma once
#ifndef __EMBER_STRING_HASH_H
#	define __EMBER_STRING_HASH_H

/*
 * @file EmberStringHash.h
 * @author PJ O Halloran
 * @date 15/12/2016
 *
 * Hashed strings. A StringHash is a 64 bit FNV-1a hash of a string, so it can be compared and
 * used as an id without keeping the text around. The "text"_id literal computes the same hash at
 * compile time, so it can be used in switch case labels.
 *
 * Debug builds (DEBUG defined) also remember each string passed to Hash() and log an error if two
 * different strings produce the same value. Release builds skip that check.
 */

#	include <cstddef>

#	include "EmberTypes.h"

namespace ember
{
	namespace core
	{
		namespace detail
		{
			constexpr U64 kFnvBasis = 14695981039346656037ull;
			constexpr U64 kFnvPrime = 1099511628211ull;

			// FNV-1a, 64 bit, over length bytes.
			constexpr U64 HashBytes( const char *str, const std::size_t length )
			{
				U64 hash = kFnvBasis;
				for ( std::size_t i = 0; i < length; ++i )
				{
					hash = ( hash ^ static_cast<U64>( static_cast<unsigned char>( str[i] ) ) ) * kFnvPrime;
				}
				return hash;
			}
		} // namespace detail

		class StringHash
		{
		public:
			constexpr StringHash() : _hash( 0 )
			{
			}

			constexpr explicit StringHash( const U64 hash ) : _hash( hash )
			{
			}

			constexpr U64 hash_code() const
			{
				return _hash;
			}

			friend constexpr bool operator==( const StringHash &a, const StringHash &b )
			{
				return a._hash == b._hash;
			}

			friend constexpr bool operator!=( const StringHash &a, const StringHash &b )
			{
				return a._hash != b._hash;
			}

			friend constexpr bool operator==( const StringHash &a, const U64 b )
			{
				return a._hash == b;
			}

			friend constexpr bool operator!=( const StringHash &a, const U64 b )
			{
				return a._hash != b;
			}

		private:
			U64 _hash;
		};

		// Hashes a string at run time. In DEBUG builds this also checks for collisions (see the top of this file).
		StringHash Hash( const char *str );

		namespace literals
		{
			// "text"_id is the hash value as a compile time U64 (usable in case labels). No collision check.
			constexpr U64 operator""_id( const char *str, std::size_t length )
			{
				return detail::HashBytes( str, length );
			}
		} // namespace literals
	} // namespace core
} // namespace ember

// This is not great to put this in a header, but I want to be able to use
// the _id literal syntax from everywhere and not clutter up codebase
// with a namespace.
using namespace ember::core::literals;

#endif
