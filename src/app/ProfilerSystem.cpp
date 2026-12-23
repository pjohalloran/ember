/*
 * @file ProfilerSystem.cpp
 * @author PJ O Halloran
 * @date 19/12/2016
 */

#include "ProfilerSystem.h"

#include "core/Ember.h"
#include "core/EmberProfiler.h"

namespace ember
{
	namespace app
	{
		const char *ProfilerSystem::Name = "Profiler";

		bool ProfilerSystem::VInitialize( int /*argc*/, char ** /*argv*/ )
		{
			if ( VInitialized() )
			{
				LOG_F( WARNING, "Tried to intialize %s when already running!", Name );
				return true;
			}

			EMBER_PROFILE_CREATE();

			LOG_F( INFO, "%s initialized", Name );
			_initialized = true;
			return true;
		}

		bool ProfilerSystem::VShutdown()
		{
			if ( !VInitialized() )
			{
				// no logging system to log warning to in this case.
				return true;
			}

			EMBER_PROFILE_DESTROY();

			LOG_F( INFO, "%s shutdown", Name );
			_initialized = false;
			return true;
		}

		const char *ProfilerSystem::VGetSystemName()
		{
			return Name;
		}
	} // namespace app
} // namespace ember
