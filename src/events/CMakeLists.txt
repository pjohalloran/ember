# Event type and the (still skeleton) event system.
ember_sources( events
	Event.cpp
	EventSystem.cpp
)

ember_tests( events
	tests/EventTests.cpp
)
