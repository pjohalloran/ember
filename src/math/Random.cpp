/*
 * @file Random.cpp
 * @author PJ O Halloran
 * @date 22/12/2016
 */

#include "Random.h"

#include <cstring>
#include <ctime>

#include <chrono>
#include <functional>

namespace ember
{
	namespace math
	{
		Random::Random() : _rand()
		{
			auto seed = static_cast<std::mt19937::result_type>( std::chrono::high_resolution_clock::now().time_since_epoch().count() );
			_rand = std::mt19937( seed );
		}

		Random::Random( U32 seed ) : _rand( static_cast<std::mt19937::result_type>( seed ) )
		{
		}

		void Random::Randomize()
		{
			auto seed = static_cast<std::mt19937::result_type>( std::chrono::high_resolution_clock::now().time_since_epoch().count() );
			_rand = std::mt19937( seed );
		}

		U32 Random::Value()
		{
			return static_cast<U32>( _rand() );
		}

		F32 Random::ValueF32()
		{
			F32 r = static_cast<F32>( Value() );
			F32 divisor = static_cast<F32>( 0xffffffff );
			return ( r / divisor ) + 0.5f;
		}

		U32 Random::Range( U32 min, U32 max )
		{
			// Draw from this object's own engine. (It used to build and clock-seed a new engine on
			// every call, so two calls close together could return the same number.)
			std::uniform_int_distribution<U32> dist( min, max );
			return dist( _rand );
		}

		F32 Random::Range( F32 min, F32 max )
		{
			std::uniform_real_distribution<F32> dist( min, max );
			return dist( _rand );
		}
	} // namespace math
} // namespace ember
