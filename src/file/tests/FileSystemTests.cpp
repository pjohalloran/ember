/*
 * @file FileSystemTests.cpp
 * @author PJ O Halloran
 * @date 16/12/2026
 *
 * Tests for FileSystem. It is created directly here, without an EmberApp.
 */

#include <catch2/catch_test_macros.hpp>

#include <filesystem>
#include <system_error>

#include "file/FileSystem.h"

using namespace ember::core;
using namespace ember::file;

TEST_CASE( "FileSystem initialises with the current directory", "[file]" )
{
	FileSystem fs( 0, 0 );
	REQUIRE( fs.VInitialize( 0, nullptr ) );

	std::error_code ec;
	REQUIRE( std::filesystem::exists( fs.GetExePath(), ec ) );
	REQUIRE( std::filesystem::is_directory( fs.GetExePath(), ec ) );
	REQUIRE( fs.VInitialize( 0, nullptr ) ); // a second call only warns
	REQUIRE( fs.VShutdown() );
}

TEST_CASE( "FileSystem reports its name", "[file]" )
{
	FileSystem fs( 0, 0 );
	REQUIRE( std::string( fs.VGetSystemName() ) == "File" );
}
