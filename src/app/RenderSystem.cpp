/*
 * @file RenderSystem.cpp
 * @author PJ O Halloran
 * @date 27/12/2016
 */

#include "RenderSystem.h"

#include "core/EmberPlatform.h"
#include "core/EmberProfiler.h"
#include "app/WindowSystem.h"
#include "app/EmberApp.h"

namespace ember
{
	namespace app
	{
		const char *RenderSystem::Name = "Render";

		bool RenderSystem::VInitialize( int /*argc*/, char ** /*argv*/ )
		{
			if ( VInitialized() )
			{
				LOG_F( WARNING, "Tried to intialize %s when already running!", Name );
				return true;
			}

			CHECK_WITH_INFO_F( Application != nullptr && Application->Window() != nullptr && Application->Window()->VInitialized(), "WindowSystem needs to be intialized before the %s", "%s", Name );

			// The GL context is made current by the WindowSystem; glad loads the GL functions through GLFW.
			const int glVersion = gladLoadGLLoader( reinterpret_cast<GLADloadproc>( glfwGetProcAddress ) );
			if ( glVersion == 0 )
			{
				LOG_F( ERROR, "Failed to load OpenGL with glad (wanted version %i.%i and core profile %i)", EMBER_GL_VERSION_MAJOR, EMBER_GL_VERSION_MINOR, EMBER_GL_CORE_PROFILE );
				return false;
			}

			LOG_F( INFO, "Loaded OpenGL %i.%i with glad (wanted version %i.%i and core profile %i), driver version = %s", GLVersion.major, GLVersion.minor, EMBER_GL_VERSION_MAJOR, EMBER_GL_VERSION_MINOR, EMBER_GL_CORE_PROFILE, reinterpret_cast<const char *>( glGetString( GL_VERSION ) ) );

			EMBER_PROFILE_BIND_OPENGL();

			LOG_F( INFO, "%s initialized", Name );
			_initialized = true;
			return true;
		}

		bool RenderSystem::VShutdown()
		{
			if ( !VInitialized() )
			{
				LOG_F( WARNING, "Tried to shutdown %s when already running!", Name );
				return true;
			}

			EMBER_PROFILE_UNBIND_OPENGL();

			LOG_F( INFO, "%s shutdown", Name );
			_initialized = false;
			return true;
		}

		const char *RenderSystem::VGetSystemName()
		{
			return Name;
		}

		void RenderSystem::Clear()
		{
			glClear( GL_COLOR_BUFFER_BIT );
		}

		void RenderSystem::SwapBuffers()
		{
			glfwSwapBuffers( Application->Window()->GetWindow() );
		}

		void RenderSystem::Draw()
		{
		}
	} // namespace app
} // namespace ember
