/*
 * Library parent_locator type test program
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
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vhdi_test_libcerror.h"
#include "vhdi_test_libvhdi.h"
#include "vhdi_test_macros.h"
#include "vhdi_test_memory.h"
#include "vhdi_test_unused.h"

#include "../libvhdi/libvhdi_parent_locator.h"
#include "../libvhdi/libvhdi_parent_locator_entry.h"

/* Parent locator with 2 entries:
 * Entry 0: key "parent_linkage" (offset 44, size 28), value "{01234567-89ab-cdef-0123-456789abcdef}" (offset 72, size 76)
 * Entry 1: key "relative_path" (offset 148, size 26), value "base.vhdx" (offset 174, size 18)
 */
uint8_t vhdi_test_parent_locator_data1[ 192 ] = {
	0xb7, 0xef, 0x4a, 0xb0, 0x9e, 0xd1, 0x81, 0x4a, 0xb7, 0x89, 0x25, 0xb8, 0xe9, 0x44, 0x59, 0x13,
	0x00, 0x00, 0x02, 0x00,
	0x2c, 0x00, 0x00, 0x00, 0x48, 0x00, 0x00, 0x00, 0x1c, 0x00, 0x4c, 0x00,
	0x94, 0x00, 0x00, 0x00, 0xae, 0x00, 0x00, 0x00, 0x1a, 0x00, 0x12, 0x00,
	'p', 0x00, 'a', 0x00, 'r', 0x00, 'e', 0x00, 'n', 0x00, 't', 0x00, '_', 0x00, 'l', 0x00,
	'i', 0x00, 'n', 0x00, 'k', 0x00, 'a', 0x00, 'g', 0x00, 'e', 0x00,
	'{', 0x00, '0', 0x00, '1', 0x00, '2', 0x00, '3', 0x00, '4', 0x00, '5', 0x00, '6', 0x00,
	'7', 0x00, '-', 0x00, '8', 0x00, '9', 0x00, 'a', 0x00, 'b', 0x00, '-', 0x00, 'c', 0x00,
	'd', 0x00, 'e', 0x00, 'f', 0x00, '-', 0x00, '0', 0x00, '1', 0x00, '2', 0x00, '3', 0x00,
	'-', 0x00, '4', 0x00, '5', 0x00, '6', 0x00, '7', 0x00, '8', 0x00, '9', 0x00, 'a', 0x00,
	'b', 0x00, 'c', 0x00, 'd', 0x00, 'e', 0x00, 'f', 0x00, '}', 0x00,
	'r', 0x00, 'e', 0x00, 'l', 0x00, 'a', 0x00, 't', 0x00, 'i', 0x00, 'v', 0x00, 'e', 0x00,
	'_', 0x00, 'p', 0x00, 'a', 0x00, 't', 0x00, 'h', 0x00,
	'b', 0x00, 'a', 0x00, 's', 0x00, 'e', 0x00, '.', 0x00, 'v', 0x00, 'h', 0x00, 'd', 0x00,
	'x', 0x00 };

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )

/* Tests the libvhdi_parent_locator_initialize function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_parent_locator_initialize(
     void )
{
	libcerror_error_t *error                 = NULL;
	libvhdi_parent_locator_t *parent_locator = NULL;
	int result                               = 0;

#if defined( HAVE_VHDI_TEST_MEMORY )
	int number_of_malloc_fail_tests          = 2;
	int number_of_memset_fail_tests          = 1;
	int test_number                          = 0;
#endif

	/* Test regular cases
	 */
	result = libvhdi_parent_locator_initialize(
	          &parent_locator,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "parent_locator",
	 parent_locator );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvhdi_parent_locator_free(
	          &parent_locator,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "parent_locator",
	 parent_locator );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvhdi_parent_locator_initialize(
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

	parent_locator = (libvhdi_parent_locator_t *) 0x12345678UL;

	result = libvhdi_parent_locator_initialize(
	          &parent_locator,
	          &error );

	parent_locator = NULL;

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_VHDI_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libvhdi_parent_locator_initialize with malloc failing
		 */
		vhdi_test_malloc_attempts_before_fail = test_number;

		result = libvhdi_parent_locator_initialize(
		          &parent_locator,
		          &error );

		if( vhdi_test_malloc_attempts_before_fail != -1 )
		{
			vhdi_test_malloc_attempts_before_fail = -1;

			if( parent_locator != NULL )
			{
				libvhdi_parent_locator_free(
				 &parent_locator,
				 NULL );
			}
		}
		else
		{
			VHDI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			VHDI_TEST_ASSERT_IS_NULL(
			 "parent_locator",
			 parent_locator );

			VHDI_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libvhdi_parent_locator_initialize with memset failing
		 */
		vhdi_test_memset_attempts_before_fail = test_number;

		result = libvhdi_parent_locator_initialize(
		          &parent_locator,
		          &error );

		if( vhdi_test_memset_attempts_before_fail != -1 )
		{
			vhdi_test_memset_attempts_before_fail = -1;

			if( parent_locator != NULL )
			{
				libvhdi_parent_locator_free(
				 &parent_locator,
				 NULL );
			}
		}
		else
		{
			VHDI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			VHDI_TEST_ASSERT_IS_NULL(
			 "parent_locator",
			 parent_locator );

			VHDI_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_VHDI_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( parent_locator != NULL )
	{
		libvhdi_parent_locator_free(
		 &parent_locator,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvhdi_parent_locator_free function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_parent_locator_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvhdi_parent_locator_free(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvhdi_parent_locator_read_data function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_parent_locator_read_data(
     void )
{
	uint8_t bad_data[ 192 ];

	libcerror_error_t *error                 = NULL;
	libvhdi_parent_locator_t *parent_locator = NULL;
	void *memcpy_result                      = NULL;
	int result                               = 0;

#if defined( HAVE_VHDI_TEST_MEMORY )
	int number_of_malloc_fail_tests          = 5;
	int test_number                          = 0;
#endif

	/* Initialize test
	 */
	result = libvhdi_parent_locator_initialize(
	          &parent_locator,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "parent_locator",
	 parent_locator );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvhdi_parent_locator_read_data(
	          NULL,
	          vhdi_test_parent_locator_data1,
	          192,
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

	result = libvhdi_parent_locator_read_data(
	          parent_locator,
	          NULL,
	          192,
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

	result = libvhdi_parent_locator_read_data(
	          parent_locator,
	          vhdi_test_parent_locator_data1,
	          (size_t) SSIZE_MAX + 1,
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

	result = libvhdi_parent_locator_read_data(
	          parent_locator,
	          vhdi_test_parent_locator_data1,
	          0,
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

	/* Truncated before entries finish
	 */
	result = libvhdi_parent_locator_read_data(
	          parent_locator,
	          vhdi_test_parent_locator_data1,
	          24,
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

	/* Invalid header type indicator
	 */
	memcpy_result = memory_copy(
	                 bad_data,
	                 vhdi_test_parent_locator_data1,
	                 192 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	bad_data[ 0 ] = 0x00;

	result = libvhdi_parent_locator_read_data(
	          parent_locator,
	          bad_data,
	          192,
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

	/* Truncated key/value data
	 */
	result = libvhdi_parent_locator_read_data(
	          parent_locator,
	          vhdi_test_parent_locator_data1,
	          50,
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

#if defined( HAVE_VHDI_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		vhdi_test_malloc_attempts_before_fail = test_number;

		result = libvhdi_parent_locator_read_data(
		          parent_locator,
		          vhdi_test_parent_locator_data1,
		          192,
		          &error );

		if( vhdi_test_malloc_attempts_before_fail != -1 )
		{
			vhdi_test_malloc_attempts_before_fail = -1;

			libvhdi_parent_locator_free(
			 &parent_locator,
			 NULL );

			result = libvhdi_parent_locator_initialize(
			          &parent_locator,
			          &error );

			VHDI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		else
		{
			VHDI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			VHDI_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_VHDI_TEST_MEMORY ) */

	/* Test regular cases
	 */
	result = libvhdi_parent_locator_read_data(
	          parent_locator,
	          vhdi_test_parent_locator_data1,
	          192,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test header already set
	 */
	result = libvhdi_parent_locator_read_data(
	          parent_locator,
	          vhdi_test_parent_locator_data1,
	          192,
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

	/* Clean up
	 */
	result = libvhdi_parent_locator_free(
	          &parent_locator,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "parent_locator",
	 parent_locator );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( parent_locator != NULL )
	{
		libvhdi_parent_locator_free(
		 &parent_locator,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvhdi_parent_locator_get_entry_by_utf8_key function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_parent_locator_get_entry_by_utf8_key(
     void )
{
	libcerror_error_t *error                 = NULL;
	libvhdi_parent_locator_t *parent_locator = NULL;
	libvhdi_parent_locator_entry_t *entry    = NULL;
	int result                               = 0;

	/* Initialize test
	 */
	result = libvhdi_parent_locator_initialize(
	          &parent_locator,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvhdi_parent_locator_read_data(
	          parent_locator,
	          vhdi_test_parent_locator_data1,
	          192,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libvhdi_parent_locator_get_entry_by_utf8_key(
	          parent_locator,
	          (uint8_t *) "parent_linkage",
	          14,
	          &entry,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "entry",
	 entry );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvhdi_parent_locator_get_entry_by_utf8_key(
	          parent_locator,
	          (uint8_t *) "relative_path",
	          13,
	          &entry,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "entry",
	 entry );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvhdi_parent_locator_get_entry_by_utf8_key(
	          parent_locator,
	          (uint8_t *) "nonexistent",
	          11,
	          &entry,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "entry",
	 entry );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvhdi_parent_locator_get_entry_by_utf8_key(
	          NULL,
	          (uint8_t *) "parent_linkage",
	          14,
	          &entry,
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

	result = libvhdi_parent_locator_get_entry_by_utf8_key(
	          parent_locator,
	          NULL,
	          14,
	          &entry,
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

	result = libvhdi_parent_locator_get_entry_by_utf8_key(
	          parent_locator,
	          (uint8_t *) "parent_linkage",
	          0,
	          &entry,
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

	result = libvhdi_parent_locator_get_entry_by_utf8_key(
	          parent_locator,
	          (uint8_t *) "parent_linkage",
	          (size_t) SSIZE_MAX,
	          &entry,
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

	result = libvhdi_parent_locator_get_entry_by_utf8_key(
	          parent_locator,
	          (uint8_t *) "parent_linkage",
	          14,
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

	/* Clean up
	 */
	result = libvhdi_parent_locator_free(
	          &parent_locator,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "parent_locator",
	 parent_locator );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( parent_locator != NULL )
	{
		libvhdi_parent_locator_free(
		 &parent_locator,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT ) */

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

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )

	VHDI_TEST_RUN(
	 "libvhdi_parent_locator_initialize",
	 vhdi_test_parent_locator_initialize );

	VHDI_TEST_RUN(
	 "libvhdi_parent_locator_free",
	 vhdi_test_parent_locator_free );

	VHDI_TEST_RUN(
	 "libvhdi_parent_locator_read_data",
	 vhdi_test_parent_locator_read_data );

	VHDI_TEST_RUN(
	 "libvhdi_parent_locator_get_entry_by_utf8_key",
	 vhdi_test_parent_locator_get_entry_by_utf8_key );

#endif /* defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
