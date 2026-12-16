/*
 * @file EmberTimer.cpp
 * @author PJ O Halloran
 * @date 18/12/2016
 */

#include "EmberTimer.h"

#include "app/EmberApp.h"
#include "app/TimeSystem.h"

namespace ember
{
	using namespace app;

	namespace core
	{
		void EmberTimer::Start()
		{
			Start( Application->Time()->GetCurrentTime() );
		}

		void EmberTimer::Stop()
		{
			Stop( Application->Time()->GetCurrentTime() );
		}

		void EmberTimer::Start( F64 now )
		{
			if ( _running )
			{
				return;
			}

			_start = now;
			_running = true;
		}

		void EmberTimer::Stop( F64 now )
		{
			if ( !_running )
			{
				return;
			}

			_end = now;
			_running = false;
		}
	} // namespace core
} // namespace ember
