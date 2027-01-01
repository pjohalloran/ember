/*
 * @file InputSystemTests.cpp
 * @author PJ O Halloran
 * @date 23/12/2026
 */

#include <catch2/catch_test_macros.hpp>

#include "input/InputSystem.h"
#include "input/IKeyboardListener.h"
#include "input/IMouseListener.h"
#include "input/IGamepadListener.h"

using namespace ember::core;
using namespace ember::input;
using namespace ember::math;

namespace
{
	struct KeyboardListener : IKeyboardListener
	{
		U32 Calls = 0;

		I32 VGetPriority() const override
		{
			return 0;
		}
		void VOnKeyPress( I32 ) override
		{
			++Calls;
		}
		void VOnKeyRelease( I32 ) override
		{
		}
		void VOnCharacterInput( U32 ) override
		{
		}
	};

	struct MouseListener : IMouseListener
	{
		U32 Calls = 0;

		I32 VGetPriority() const override
		{
			return 0;
		}
		void VOnButtonPress( I32 ) override
		{
			++Calls;
		}
		void VOnButtonRelease( I32 ) override
		{
		}
		void VOnMove( const Point2 &, const Point2 & ) override
		{
		}
		void VOnScroll( const Point2 & ) override
		{
		}
		void VOnFileDrop( const char **, int ) override
		{
		}
	};

	struct GamepadListener : IGamepadListener
	{
		U32 Calls = 0;

		I32 VGetPriority() const override
		{
			return 0;
		}
		void VOnConnect( I32 ) override
		{
			++Calls;
		}
		void VOnDisconnect( I32 ) override
		{
		}
	};

	template <typename T, typename Trigger>
	void CheckListenerRemoval( Trigger trigger )
	{
		InputSystem input( 0, 0 );
		T first, middle, last;
		REQUIRE_FALSE( input.Remove( &first ) );
		REQUIRE( input.Add( &first ) );
		REQUIRE( input.Add( &middle ) );
		REQUIRE( input.Add( &last ) );
		REQUIRE( input.Remove( &middle ) );
		REQUIRE_FALSE( input.Remove( &middle ) );
		trigger( input );
		REQUIRE( first.Calls == 1 );
		REQUIRE( middle.Calls == 0 );
		REQUIRE( last.Calls == 1 );

		REQUIRE( input.Remove( &last ) );
		trigger( input );
		REQUIRE( first.Calls == 2 );
		REQUIRE( last.Calls == 1 );

		REQUIRE( input.Remove( &first ) );
		trigger( input );
		REQUIRE( first.Calls == 2 );
		REQUIRE( middle.Calls == 0 );
		REQUIRE( last.Calls == 1 );
		REQUIRE_FALSE( input.Remove( &first ) );
		REQUIRE( input.Add( &first ) );
		trigger( input );
		REQUIRE( first.Calls == 3 );
	}
} // namespace

TEST_CASE( "InputSystem removes keyboard listeners from dispatch", "[input]" )
{
	CheckListenerRemoval<KeyboardListener>( []( InputSystem &input )
											{ input.TriggerKey( GLFW_KEY_A, 0, GLFW_PRESS, 0 ); } );
}

TEST_CASE( "InputSystem removes mouse listeners from dispatch", "[input]" )
{
	CheckListenerRemoval<MouseListener>( []( InputSystem &input )
										 { input.TriggerMouseButton( GLFW_MOUSE_BUTTON_LEFT, GLFW_PRESS, 0 ); } );
}

TEST_CASE( "InputSystem removes gamepad listeners from dispatch", "[input]" )
{
	CheckListenerRemoval<GamepadListener>( []( InputSystem &input )
										   { input.TriggerGamePadConnnection( GLFW_JOYSTICK_1, GLFW_CONNECTED ); } );
}
