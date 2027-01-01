/*
 * Tools getopt functions test program
 *
 * Copyright (C) 2012-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <file_stream.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vhdi_test_macros.h"
#include "vhdi_test_unused.h"

#include "../vhditools/vhditools_getopt.h"

/* The test options used by the tests
 */
static const vhditools_option_t vhdi_test_tools_getopt_options[] =
{
	{ 'X', "extended_options", "extended options to pass to sub system with a very long description that wraps across multiple lines" },
	{ 'h', NULL, "shows this help" },
	{ 0, "source", "the source file" },
	{ 'v', NULL, NULL }
};

/* Tests the vhditools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_tools_getopt_get_options_string(
     void )
{
	system_character_t options_string[ 16 ];

	size_t options_string_length = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = vhditools_getopt_get_options_string(
	          vhdi_test_tools_getopt_options,
	          4,
	          options_string,
	          16 );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	options_string_length = system_string_length(
	                         options_string );

	VHDI_TEST_ASSERT_EQUAL_SIZE(
	 "options_string_length",
	 options_string_length,
	 (size_t) 3 );

	result = system_string_compare(
	          options_string,
	          _SYSTEM_STRING( "X:h" ),
	          3 );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test without options
	 */
	result = vhditools_getopt_get_options_string(
	          vhdi_test_tools_getopt_options,
	          0,
	          options_string,
	          16 );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_EQUAL_UINT8(
	 "options_string[ 0 ]",
	 (uint8_t) options_string[ 0 ],
	 0 );

	/* Test error cases
	 */
	result = vhditools_getopt_get_options_string(
	          NULL,
	          4,
	          options_string,
	          16 );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = vhditools_getopt_get_options_string(
	          vhdi_test_tools_getopt_options,
	          4,
	          NULL,
	          16 );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = vhditools_getopt_get_options_string(
	          vhdi_test_tools_getopt_options,
	          4,
	          options_string,
	          0 );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = vhditools_getopt_get_options_string(
	          vhdi_test_tools_getopt_options,
	          4,
	          options_string,
	          3 );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the vhditools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_tools_getopt_wrapped_fprint(
     void )
{
	const char *long_text = "word1 word2 word3\nvery_long_unbreakable_token_exceeding_maximum_line_length next";
	FILE *file_stream     = NULL;
	int result            = 0;

	/* Test error cases
	 */
	vhditools_getopt_wrapped_fprint(
	 NULL,
	 40,
	 0,
	 "  ",
	 long_text,
	 78 );

	/* Test regular cases
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "vhdi_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vhditools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 10,
	 "    ",
	 long_text,
	 78 );

	vhditools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 0,
	 NULL,
	 "short",
	 5 );

	vhditools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 0,
	 "  ",
	 NULL,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	return( 0 );
}

/* Tests the vhditools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_tools_getopt_usage_fprint(
     void )
{
	FILE *file_stream = NULL;
	int result        = 0;

	/* Test error cases
	 */
	vhditools_getopt_usage_fprint(
	 NULL,
	 "vhditest",
	 "description",
	 vhdi_test_tools_getopt_options,
	 4 );

	/* Test regular cases
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "vhdi_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vhditools_getopt_usage_fprint(
	 file_stream,
	 "vhditest",
	 "Use vhditest to test getopt usage printing.",
	 vhdi_test_tools_getopt_options,
	 4 );

	vhditools_getopt_usage_fprint(
	 file_stream,
	 "vhditest",
	 NULL,
	 vhdi_test_tools_getopt_options,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc VHDI_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] VHDI_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc VHDI_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] VHDI_TEST_ATTRIBUTE_UNUSED )
#endif
{
	VHDI_TEST_UNREFERENCED_PARAMETER( argc )
	VHDI_TEST_UNREFERENCED_PARAMETER( argv )

	VHDI_TEST_RUN(
	 "vhditools_getopt_get_options_string",
	 vhdi_test_tools_getopt_get_options_string );

	VHDI_TEST_RUN(
	 "vhditools_getopt_wrapped_fprint",
	 vhdi_test_tools_getopt_wrapped_fprint );

	VHDI_TEST_RUN(
	 "vhditools_getopt_usage_fprint",
	 vhdi_test_tools_getopt_usage_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
