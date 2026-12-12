/*
 * @file FileSystem.cpp
 * @author PJ O Halloran
 * @date 27/12/2016
 */

#include "FileSystem.h"

#include <filesystem>
#include <system_error>

namespace ember
{
	namespace file
	{
		const char *FileSystem::Name = "File";

		bool FileSystem::VInitialize( int /*argc*/, char ** /*argv*/ )
		{
			if ( VInitialized() )
			{
				LOG_F( WARNING, "Tried to intialize %s when already running!", Name );
				return true;
			}

			std::error_code ec;
			_exePath = std::filesystem::current_path( ec );
			if ( ec )
			{
				LOG_F( ERROR, "Failed to get the current directory: %s", ec.message().c_str() );
				return false;
			}


			DLOG_F( INFO, "FileSystem using ExePath = %s", _exePath.string().c_str() );

			LOG_F( INFO, "%s initialized", Name );
			_initialized = true;
			return true;
		}

		bool FileSystem::VShutdown()
		{
			if ( !VInitialized() )
			{
				LOG_F( WARNING, "Tried to shutdown %s when already running!", Name );
				return true;
			}

			LOG_F( INFO, "%s shutdown", Name );
			_initialized = false;
			return true;
		}

		const char *FileSystem::VGetSystemName()
		{
			return Name;
		}
	} // namespace file
} // namespace ember
