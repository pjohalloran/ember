#pragma once
#ifndef __EMBER_PROFILER_H
#	define __EMBER_PROFILER_H

/*
 * @file EmberProfiler.h
 * @author PJ O Halloran
 * @date 13/12/2026
 *
 * The only place that knows which profiler ember uses (Tracy today). Engine code calls the
 * EMBER_PROFILE_* macros and never Tracy directly, so the profiler can
 * be swapped by changing this header only.
 *
 * With EMBER_ENABLE_PROFILER off (the CMake option, see defines.md) every macro expands to
 * nothing and Tracy is neither included nor linked.
 *
 * Sample names are plain identifiers, not strings: EMBER_PROFILE_BEGIN_CPU( VUpdate ). A
 * BEGIN needs an END with the same name in the same scope, or use the scoped variants.
 *
 * OpenGL GPU zones: Tracy turns them off on Apple platforms (its OpenGL timestamps are
 * unreliable there), so on macOS the OpenGL macros are empty and only CPU zones, frame marks
 * and the profiler run. On Windows and Linux they are on (untested).
 */

#	ifndef EMBER_ENABLE_PROFILER
#		define EMBER_ENABLE_PROFILER 0
#	endif

#	if EMBER_ENABLE_PROFILER

// TRACY_ENABLE comes from the Tracy::TracyClient CMake target.
#		include <tracy/Tracy.hpp>
#		include <tracy/TracyC.h>

// Tracy starts and stops itself, so there is nothing to create or destroy.
#		define EMBER_PROFILE_CREATE()
#		define EMBER_PROFILE_DESTROY()

// Marks the end of a frame (call once per frame).
#		define EMBER_PROFILE_FRAME_MARK() FrameMark

#		define EMBER_PROFILE_BEGIN_CPU( name ) TracyCZoneN( emberZone_##name, #name, 1 )
#		define EMBER_PROFILE_END_CPU( name ) TracyCZoneEnd( emberZone_##name )

// Begin now, end when the enclosing scope exits. C++ only.
#		define EMBER_PROFILE_SCOPED_CPU( name ) ZoneScopedN( #name )

#		ifndef __APPLE__

// Needs the GL function declarations before Tracy's header.
#			include <glad/glad.h>
#			include <tracy/TracyOpenGL.hpp>

// Call BIND once the OpenGL context is current, before any OpenGL zone. COLLECT once per frame, after the buffer swap.
#			define EMBER_PROFILE_BIND_OPENGL() TracyGpuContext
#			define EMBER_PROFILE_UNBIND_OPENGL()
#			define EMBER_PROFILE_GPU_COLLECT() TracyGpuCollect
#			define EMBER_PROFILE_SCOPED_OPENGL( name ) TracyGpuZone( #name )

#		endif

#	endif

#	ifndef EMBER_PROFILE_CREATE
#		define EMBER_PROFILE_CREATE()
#		define EMBER_PROFILE_DESTROY()
#		define EMBER_PROFILE_FRAME_MARK()
#		define EMBER_PROFILE_BEGIN_CPU( name )
#		define EMBER_PROFILE_END_CPU( name )
#		define EMBER_PROFILE_SCOPED_CPU( name )
#	endif

#	ifndef EMBER_PROFILE_BIND_OPENGL
#		define EMBER_PROFILE_BIND_OPENGL()
#		define EMBER_PROFILE_UNBIND_OPENGL()
#		define EMBER_PROFILE_GPU_COLLECT()
#		define EMBER_PROFILE_SCOPED_OPENGL( name )
#	endif

#endif
