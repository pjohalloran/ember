#pragma once
#ifndef __EMBER_RANDOM_H
#	define __EMBER_RANDOM_H

/*
 * @file Random.h
 * @date 22/12/2016
 */

#	include "core/EmberTypes.h"

#	include <random>

namespace ember
{
	namespace math
	{
		using namespace ember::core;

		class Random
		{
			private:
			std::mt19937 _rand;

			public:
			// Seeded from the clock.
			Random();

			// A fixed seed gives the same sequence every run (for tests and replays).
			explicit Random( U32 seed );

			~Random() {};

			void Randomize();

			U32 Value();

			// From 0 to 1, inclusive on both ends.
			F32 ValueF32();

			// Inclusive on both ends. min must not be greater than max.
			U32 Range( U32 min, U32 max );

			// From min up to (but not including) max, as std::uniform_real_distribution does.
			F32 Range( F32 min, F32 max );

			inline F32 Range01()
			{
				return Range( 0.0f, 1.0f );
			};
		};
	} // namespace math
} // namespace ember

#	undef CMATH_N

#endif
