# Basic types, string hashing, variants, timer and the EASTL allocator hooks.
ember_sources( core
	Ember.cpp
	EmberStringHash.cpp
	EmberTimer.cpp
	EmberVariant.cpp
	ember_eastl_memory.cpp
)

ember_tests( core
	tests/CoreTypesTests.cpp
	tests/EmberEndianConvTests.cpp
	tests/EmberTimerTests.cpp
	tests/EmberVariantTests.cpp
	tests/StringHashTests.cpp
)
