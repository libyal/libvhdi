/*
 * Tools byte_size_string functions test program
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

#include "vhdi_test_libcerror.h"
#include "vhdi_test_macros.h"
#include "vhdi_test_unused.h"

#include "../vhditools/byte_size_string.h"

/* Tests the byte_size_string_create function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_tools_byte_size_string_create(
     void )
{
	system_character_t byte_size_string[ 32 ];

	uint64_t test_sizes[ 10 ] = {
		0ULL,
		512ULL,
		1536ULL,
		1024ULL * 1024ULL,
		1024ULL * 1024ULL * 1024ULL,
		1024ULL * 1024ULL * 1024ULL * 1024ULL,
		1024ULL * 1024ULL * 1024ULL * 1024ULL * 1024ULL,
		1024ULL * 1024ULL * 1024ULL * 1024ULL * 1024ULL * 1024ULL,
		1000ULL * 1000ULL * 1000ULL * 1000ULL * 1000ULL * 1000ULL,
		9999ULL };

	libcerror_error_t *error = NULL;
	int result               = 0;
	int test_index           = 0;

	/* Test regular cases (MEBIBYTE and MEGABYTE)
	 */
	for( test_index = 0;
	     test_index < 10;
	     test_index++ )
	{
		result = byte_size_string_create(
		          byte_size_string,
		          32,
		          test_sizes[ test_index ],
		          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VHDI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = byte_size_string_create(
		          byte_size_string,
		          32,
		          test_sizes[ test_index ],
		          BYTE_SIZE_STRING_UNIT_MEGABYTE,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VHDI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test remainder > 9 clamping (e.g. 1024 + 999 = 2023 in MEBIBYTE)
	 */
	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          2023ULL,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = byte_size_string_create(
	          NULL,
	          32,
	          1024,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = byte_size_string_create(
	          byte_size_string,
	          8,
	          1024,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the byte_size_string_convert function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_tools_byte_size_string_convert(
     void )
{
	const system_character_t *test_strings[ 16 ] = {
		_SYSTEM_STRING( "512 B" ),
		_SYSTEM_STRING( "1 KiB" ),
		_SYSTEM_STRING( "1.50 KiB" ),
		_SYSTEM_STRING( "2.256 MiB" ),
		_SYSTEM_STRING( "2 MB" ),
		_SYSTEM_STRING( "3 GiB" ),
		_SYSTEM_STRING( "4 TiB" ),
		_SYSTEM_STRING( "1 PiB" ),
		_SYSTEM_STRING( "1 EiB" ),
		_SYSTEM_STRING( "1 ZiB" ),
		_SYSTEM_STRING( "1 YiB" ),
		_SYSTEM_STRING( "1 k" ),
		_SYSTEM_STRING( "2 m" ),
		_SYSTEM_STRING( "3 g" ),
		_SYSTEM_STRING( "4 t" ),
		_SYSTEM_STRING( "512" ) };

	libcerror_error_t *error = NULL;
	size_t string_length     = 0;
	uint64_t size            = 0;
	int result               = 0;
	int test_index           = 0;

	/* Test regular cases
	 */
	for( test_index = 0;
	     test_index < 16;
	     test_index++ )
	{
		string_length = system_string_length(
		                 test_strings[ test_index ] );

		result = byte_size_string_convert(
		          test_strings[ test_index ],
		          string_length,
		          &size,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VHDI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = byte_size_string_convert(
	          NULL,
	          4,
	          &size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "512 B" ),
	          5,
	          NULL,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Invalid units
	 */
	result = byte_size_string_convert(
	          _SYSTEM_STRING( "100 XX" ),
	          6,
	          &size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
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
	 "byte_size_string_create",
	 vhdi_test_tools_byte_size_string_create );

	VHDI_TEST_RUN(
	 "byte_size_string_convert",
	 vhdi_test_tools_byte_size_string_convert );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
