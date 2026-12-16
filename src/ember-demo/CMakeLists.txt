# Demo application that runs the engine. It is not a test suite.
add_executable( ember-demo main.cpp )
target_link_libraries( ember-demo PRIVATE ember )
ember_enable_warnings( ember-demo )
