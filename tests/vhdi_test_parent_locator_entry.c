/*
 * Library parent_locator_entry type test program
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
#include "vhdi_test_libuna.h"
#include "vhdi_test_libvhdi.h"
#include "vhdi_test_macros.h"
#include "vhdi_test_memory.h"
#include "vhdi_test_unused.h"

#include "../libvhdi/libvhdi_parent_locator_entry.h"

uint8_t vhdi_test_parent_locator_entry_data1[ 12 ] = {
	0x50, 0x00, 0x00, 0x00, 0x6c, 0x00, 0x00, 0x00, 0x1c, 0x00, 0x4c, 0x00 };

/* Parent locator buffer with key "parent_linkage" at offset 0x50 (28 bytes)
 * and value "{01234567-89ab-cdef-0123-456789abcdef}" at offset 0x6c (76 bytes)
 */
uint8_t vhdi_test_parent_locator_entry_key_value_data1[ 184 ] = {
	0xb7, 0xef, 0x4a, 0xb0, 0x9e, 0xd1, 0x81, 0x4a, 0xb7, 0x89, 0x25, 0xb8, 0xe9, 0x44, 0x59, 0x13,
	0x00, 0x00, 0x01, 0x00,
	0x50, 0x00, 0x00, 0x00, 0x6c, 0x00, 0x00, 0x00, 0x1c, 0x00, 0x4c, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	'p', 0x00, 'a', 0x00, 'r', 0x00, 'e', 0x00, 'n', 0x00, 't', 0x00, '_', 0x00, 'l', 0x00,
	'i', 0x00, 'n', 0x00, 'k', 0x00, 'a', 0x00, 'g', 0x00, 'e', 0x00,
	'{', 0x00, '0', 0x00, '1', 0x00, '2', 0x00, '3', 0x00, '4', 0x00, '5', 0x00, '6', 0x00,
	'7', 0x00, '-', 0x00, '8', 0x00, '9', 0x00, 'a', 0x00, 'b', 0x00, '-', 0x00, 'c', 0x00,
	'd', 0x00, 'e', 0x00, 'f', 0x00, '-', 0x00, '0', 0x00, '1', 0x00, '2', 0x00, '3', 0x00,
	'-', 0x00, '4', 0x00, '5', 0x00, '6', 0x00, '7', 0x00, '8', 0x00, '9', 0x00, 'a', 0x00,
	'b', 0x00, 'c', 0x00, 'd', 0x00, 'e', 0x00, 'f', 0x00, '}', 0x00 };

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )

/* Tests the libvhdi_parent_locator_entry_initialize function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_parent_locator_entry_initialize(
     void )
{
	libcerror_error_t *error                             = NULL;
	libvhdi_parent_locator_entry_t *parent_locator_entry = NULL;
	int result                                           = 0;

#if defined( HAVE_VHDI_TEST_MEMORY )
	int number_of_malloc_fail_tests                      = 1;
	int number_of_memset_fail_tests                      = 1;
	int test_number                                      = 0;
#endif

	/* Test regular cases
	 */
	result = libvhdi_parent_locator_entry_initialize(
	          &parent_locator_entry,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "parent_locator_entry",
	 parent_locator_entry );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvhdi_parent_locator_entry_free(
	          &parent_locator_entry,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "parent_locator_entry",
	 parent_locator_entry );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvhdi_parent_locator_entry_initialize(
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

	parent_locator_entry = (libvhdi_parent_locator_entry_t *) 0x12345678UL;

	result = libvhdi_parent_locator_entry_initialize(
	          &parent_locator_entry,
	          &error );

	parent_locator_entry = NULL;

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
		/* Test libvhdi_parent_locator_entry_initialize with malloc failing
		 */
		vhdi_test_malloc_attempts_before_fail = test_number;

		result = libvhdi_parent_locator_entry_initialize(
		          &parent_locator_entry,
		          &error );

		if( vhdi_test_malloc_attempts_before_fail != -1 )
		{
			vhdi_test_malloc_attempts_before_fail = -1;

			if( parent_locator_entry != NULL )
			{
				libvhdi_parent_locator_entry_free(
				 &parent_locator_entry,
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
			 "parent_locator_entry",
			 parent_locator_entry );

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
		/* Test libvhdi_parent_locator_entry_initialize with memset failing
		 */
		vhdi_test_memset_attempts_before_fail = test_number;

		result = libvhdi_parent_locator_entry_initialize(
		          &parent_locator_entry,
		          &error );

		if( vhdi_test_memset_attempts_before_fail != -1 )
		{
			vhdi_test_memset_attempts_before_fail = -1;

			if( parent_locator_entry != NULL )
			{
				libvhdi_parent_locator_entry_free(
				 &parent_locator_entry,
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
			 "parent_locator_entry",
			 parent_locator_entry );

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
	if( parent_locator_entry != NULL )
	{
		libvhdi_parent_locator_entry_free(
		 &parent_locator_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvhdi_parent_locator_entry_free function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_parent_locator_entry_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvhdi_parent_locator_entry_free(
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

/* Tests the libvhdi_parent_locator_entry_read_data function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_parent_locator_entry_read_data(
     void )
{
	libcerror_error_t *error                             = NULL;
	libvhdi_parent_locator_entry_t *parent_locator_entry = NULL;
	int result                                           = 0;

	/* Initialize test
	 */
	result = libvhdi_parent_locator_entry_initialize(
	          &parent_locator_entry,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "parent_locator_entry",
	 parent_locator_entry );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvhdi_parent_locator_entry_read_data(
	          parent_locator_entry,
	          vhdi_test_parent_locator_entry_data1,
	          12,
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
	result = libvhdi_parent_locator_entry_read_data(
	          NULL,
	          vhdi_test_parent_locator_entry_data1,
	          12,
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

	result = libvhdi_parent_locator_entry_read_data(
	          parent_locator_entry,
	          NULL,
	          12,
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

	result = libvhdi_parent_locator_entry_read_data(
	          parent_locator_entry,
	          vhdi_test_parent_locator_entry_data1,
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

	result = libvhdi_parent_locator_entry_read_data(
	          parent_locator_entry,
	          vhdi_test_parent_locator_entry_data1,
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

	/* Clean up
	 */
	result = libvhdi_parent_locator_entry_free(
	          &parent_locator_entry,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "parent_locator_entry",
	 parent_locator_entry );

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
	if( parent_locator_entry != NULL )
	{
		libvhdi_parent_locator_entry_free(
		 &parent_locator_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvhdi_parent_locator_entry_read_key_value_data function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_parent_locator_entry_read_key_value_data(
     void )
{
	libcerror_error_t *error                             = NULL;
	libvhdi_parent_locator_entry_t *parent_locator_entry = NULL;
	int result                                           = 0;

#if defined( HAVE_VHDI_TEST_MEMORY )
	int number_of_malloc_fail_tests                      = 2;
	int number_of_memcpy_fail_tests                      = 2;
	int test_number                                      = 0;
#endif

	/* Initialize test
	 */
	result = libvhdi_parent_locator_entry_initialize(
	          &parent_locator_entry,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "parent_locator_entry",
	 parent_locator_entry );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvhdi_parent_locator_entry_read_data(
	          parent_locator_entry,
	          vhdi_test_parent_locator_entry_data1,
	          12,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases before regular read
	 */
	result = libvhdi_parent_locator_entry_read_key_value_data(
	          NULL,
	          vhdi_test_parent_locator_entry_key_value_data1,
	          184,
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

	result = libvhdi_parent_locator_entry_read_key_value_data(
	          parent_locator_entry,
	          NULL,
	          184,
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

	result = libvhdi_parent_locator_entry_read_key_value_data(
	          parent_locator_entry,
	          vhdi_test_parent_locator_entry_key_value_data1,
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

	/* Key data offset out of bounds (data_size too small)
	 */
	result = libvhdi_parent_locator_entry_read_key_value_data(
	          parent_locator_entry,
	          vhdi_test_parent_locator_entry_key_value_data1,
	          0x40,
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

	/* Key data size out of bounds
	 */
	result = libvhdi_parent_locator_entry_read_key_value_data(
	          parent_locator_entry,
	          vhdi_test_parent_locator_entry_key_value_data1,
	          0x54,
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

	/* Value data offset out of bounds
	 */
	parent_locator_entry->value_data_offset = 0;

	result = libvhdi_parent_locator_entry_read_key_value_data(
	          parent_locator_entry,
	          vhdi_test_parent_locator_entry_key_value_data1,
	          184,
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

	parent_locator_entry->value_data_offset = 0x6c;

	/* Value data size out of bounds
	 */
	result = libvhdi_parent_locator_entry_read_key_value_data(
	          parent_locator_entry,
	          vhdi_test_parent_locator_entry_key_value_data1,
	          0x70,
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

		result = libvhdi_parent_locator_entry_read_key_value_data(
		          parent_locator_entry,
		          vhdi_test_parent_locator_entry_key_value_data1,
		          184,
		          &error );

		if( vhdi_test_malloc_attempts_before_fail != -1 )
		{
			vhdi_test_malloc_attempts_before_fail = -1;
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
	for( test_number = 0;
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		vhdi_test_memcpy_attempts_before_fail = test_number;

		result = libvhdi_parent_locator_entry_read_key_value_data(
		          parent_locator_entry,
		          vhdi_test_parent_locator_entry_key_value_data1,
		          184,
		          &error );

		if( vhdi_test_memcpy_attempts_before_fail != -1 )
		{
			vhdi_test_memcpy_attempts_before_fail = -1;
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
	result = libvhdi_parent_locator_entry_read_key_value_data(
	          parent_locator_entry,
	          vhdi_test_parent_locator_entry_key_value_data1,
	          184,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Key data already set
	 */
	result = libvhdi_parent_locator_entry_read_key_value_data(
	          parent_locator_entry,
	          vhdi_test_parent_locator_entry_key_value_data1,
	          184,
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

	/* Value data already set (with key_data NULL)
	 */
	memory_free(
	 parent_locator_entry->key_data );

	parent_locator_entry->key_data = NULL;

	result = libvhdi_parent_locator_entry_read_key_value_data(
	          parent_locator_entry,
	          vhdi_test_parent_locator_entry_key_value_data1,
	          184,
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
	result = libvhdi_parent_locator_entry_free(
	          &parent_locator_entry,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "parent_locator_entry",
	 parent_locator_entry );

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
	if( parent_locator_entry != NULL )
	{
		libvhdi_parent_locator_entry_free(
		 &parent_locator_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvhdi_parent_locator_compare_key_with_utf8_string function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_parent_locator_compare_key_with_utf8_string(
     void )
{
	libcerror_error_t *error                             = NULL;
	libvhdi_parent_locator_entry_t *parent_locator_entry = NULL;
	int result                                           = 0;

	/* Initialize test
	 */
	result = libvhdi_parent_locator_entry_initialize(
	          &parent_locator_entry,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "parent_locator_entry",
	 parent_locator_entry );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvhdi_parent_locator_entry_read_data(
	          parent_locator_entry,
	          vhdi_test_parent_locator_entry_data1,
	          12,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvhdi_parent_locator_entry_read_key_value_data(
	          parent_locator_entry,
	          vhdi_test_parent_locator_entry_key_value_data1,
	          184,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libvhdi_parent_locator_compare_key_with_utf8_string(
	          parent_locator_entry,
	          (uint8_t *) "parent_linkage",
	          14,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvhdi_parent_locator_compare_key_with_utf8_string(
	          parent_locator_entry,
	          (uint8_t *) "volume_path",
	          11,
	          &error );

	VHDI_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvhdi_parent_locator_compare_key_with_utf8_string(
	          NULL,
	          (uint8_t *) "parent_linkage",
	          14,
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

	result = libvhdi_parent_locator_compare_key_with_utf8_string(
	          parent_locator_entry,
	          NULL,
	          14,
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
	result = libvhdi_parent_locator_entry_free(
	          &parent_locator_entry,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "parent_locator_entry",
	 parent_locator_entry );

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
	if( parent_locator_entry != NULL )
	{
		libvhdi_parent_locator_entry_free(
		 &parent_locator_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvhdi_parent_locator_get_value_as_guid function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_parent_locator_get_value_as_guid(
     void )
{
	uint8_t expected_guid[ 16 ] = {
		0x01, 0x23, 0x45, 0x67, 0x89, 0xab, 0xcd, 0xef, 0x01, 0x23, 0x45, 0x67, 0x89, 0xab, 0xcd, 0xef };

	uint8_t guid_data[ 16 ];

	libcerror_error_t *error                             = NULL;
	libvhdi_parent_locator_entry_t *parent_locator_entry = NULL;
	int result                                           = 0;

#if defined( HAVE_VHDI_TEST_MEMORY )
	int number_of_malloc_fail_tests                      = 1;
	int test_number                                      = 0;
#endif

	/* Initialize test
	 */
	result = libvhdi_parent_locator_entry_initialize(
	          &parent_locator_entry,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "parent_locator_entry",
	 parent_locator_entry );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvhdi_parent_locator_entry_read_data(
	          parent_locator_entry,
	          vhdi_test_parent_locator_entry_data1,
	          12,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvhdi_parent_locator_entry_read_key_value_data(
	          parent_locator_entry,
	          vhdi_test_parent_locator_entry_key_value_data1,
	          184,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libvhdi_parent_locator_get_value_as_guid(
	          parent_locator_entry,
	          guid_data,
	          16,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          guid_data,
	          expected_guid,
	          16 );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libvhdi_parent_locator_get_value_as_guid(
	          NULL,
	          guid_data,
	          16,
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

	result = libvhdi_parent_locator_get_value_as_guid(
	          parent_locator_entry,
	          NULL,
	          16,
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

	result = libvhdi_parent_locator_get_value_as_guid(
	          parent_locator_entry,
	          guid_data,
	          8,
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

		result = libvhdi_parent_locator_get_value_as_guid(
		          parent_locator_entry,
		          guid_data,
		          16,
		          &error );

		if( vhdi_test_malloc_attempts_before_fail != -1 )
		{
			vhdi_test_malloc_attempts_before_fail = -1;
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

	/* Invalid GUID string
	 */
	parent_locator_entry->value_data[ 0 ] = 'X';

	result = libvhdi_parent_locator_get_value_as_guid(
	          parent_locator_entry,
	          guid_data,
	          16,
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

	/* Invalid value_data (NULL)
	 */
	memory_free(
	 parent_locator_entry->value_data );

	parent_locator_entry->value_data = NULL;

	result = libvhdi_parent_locator_get_value_as_guid(
	          parent_locator_entry,
	          guid_data,
	          16,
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
	result = libvhdi_parent_locator_entry_free(
	          &parent_locator_entry,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "parent_locator_entry",
	 parent_locator_entry );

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
	if( parent_locator_entry != NULL )
	{
		libvhdi_parent_locator_entry_free(
		 &parent_locator_entry,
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
	 "libvhdi_parent_locator_entry_initialize",
	 vhdi_test_parent_locator_entry_initialize );

	VHDI_TEST_RUN(
	 "libvhdi_parent_locator_entry_free",
	 vhdi_test_parent_locator_entry_free );

	VHDI_TEST_RUN(
	 "libvhdi_parent_locator_entry_read_data",
	 vhdi_test_parent_locator_entry_read_data );

	VHDI_TEST_RUN(
	 "libvhdi_parent_locator_entry_read_key_value_data",
	 vhdi_test_parent_locator_entry_read_key_value_data );

	VHDI_TEST_RUN(
	 "libvhdi_parent_locator_compare_key_with_utf8_string",
	 vhdi_test_parent_locator_compare_key_with_utf8_string );

	VHDI_TEST_RUN(
	 "libvhdi_parent_locator_get_value_as_guid",
	 vhdi_test_parent_locator_get_value_as_guid );

#endif /* defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
