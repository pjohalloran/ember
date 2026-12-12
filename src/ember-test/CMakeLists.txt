# Demo application that runs the engine. It is not a test suite.
add_executable( ember-test main.cpp )
target_link_libraries( ember-test PRIVATE ember )
