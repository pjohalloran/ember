#pragma once
#ifndef __EMBER_TIMER_H
#	define __EMBER_TIMER_H

/*
 * @file EmberTimer.h
 * @author PJ O Halloran
 * @date 14/12/2016
 */

#	include "EmberTypes.h"

namespace ember
{
	namespace core
	{
		class EmberTimer
		{
			private:
			F64 _start;
			F64 _end;
			bool _running;

			public:
			EmberTimer() : _start( -1.0 ), _end( -1.0 ), _running( false )
			{
			}

			~EmberTimer()
			{
			}

			inline F64 Duration() const
			{
				return _end - _start;
			}

			inline bool Running() const
			{
				return _running;
			}

			inline void Reset()
			{
				_running = false;
				_start = _end = -1.0;
			}

			// Start and Stop read the time from the app's TimeSystem.
			void Start();

			void Stop();

			// With an explicit time in seconds, so no running EmberApp is needed (for tests).
			void Start( F64 now );

			void Stop( F64 now );
		};
	} // namespace core
} // namespace ember
#endif
