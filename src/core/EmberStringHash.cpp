/*
 * @file EmberStringHash.cpp
 * @author PJ O Halloran
 * @date 15/12/2016
 */

#include <cstring>

#include <loguru/loguru.hpp>

#include "EmberStringHash.h"

#if defined( DEBUG )
#	include <mutex>
#	include <string>
#	include <unordered_map>
#endif

namespace ember
{
	namespace core
	{
#if defined( DEBUG )
		namespace
		{
			// Debug only: every string passed to Hash(), so two different strings with one hash can be reported.
			std::mutex gHashRegistryMutex;

			std::unordered_map<U64, std::string> &HashRegistry()
			{
				static std::unordered_map<U64, std::string> registry;
				return registry;
			}
		} // namespace
#endif

		StringHash Hash( const char *str )
		{
			DCHECK_NOTNULL_F( str, "Hash() invalid parameter" );

			const U64 hash = detail::HashBytes( str, std::strlen( str ) );

#if defined( DEBUG )
			{
				std::lock_guard<std::mutex> lock( gHashRegistryMutex );
				auto result = HashRegistry().emplace( hash, str );
				if ( !result.second && result.first->second != str )
				{
					LOG_F( ERROR, "StringHash collision: \"%s\" and \"%s\" both hash to %llu", result.first->second.c_str(), str,
						   static_cast<unsigned long long>( hash ) );
				}
			}
#endif

			return StringHash( hash );
		}
	} // namespace core
} // namespace ember
