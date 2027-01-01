/*
 * Library region_table type test program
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

#include "vhdi_test_functions.h"
#include "vhdi_test_libbfio.h"
#include "vhdi_test_libcerror.h"
#include "vhdi_test_libvhdi.h"
#include "vhdi_test_macros.h"
#include "vhdi_test_memory.h"
#include "vhdi_test_unused.h"

#include "../libvhdi/libvhdi_checksum.h"
#include "../libvhdi/libvhdi_region_table.h"
#include "../libvhdi/libvhdi_region_table_entry.h"
#include "../libvhdi/libvhdi_region_type_identifier.h"

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )

/* Generates a 64 KiB region table buffer with 2 entries and valid CRC-32 checksum
 * Returns a newly allocated buffer if successful or NULL on error
 */
static uint8_t *vhdi_test_region_table_generate_data(
                 size_t *data_size )
{
	uint8_t *data     = NULL;
	size_t total_size = 64 * 1024;
	uint32_t checksum = 0;

	if( data_size == NULL )
	{
		return( NULL );
	}
	data = (uint8_t *) memory_allocate(
	                    total_size );

	if( data == NULL )
	{
		return( NULL );
	}
	if( memory_set(
	     data,
	     0,
	     total_size ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	/* Header: signature "regi", checksum (4 bytes), entry_count = 2
	 */
	if( memory_copy(
	     data,
	     "regi",
	     4 ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 8 ] ),
	 2 );

	/* Entry 0 at offset 16: BAT
	 */
	if( memory_copy(
	     &( data[ 16 ] ),
	     libvhdi_region_type_identifier_block_allocation_table,
	     16 ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( data[ 32 ] ),
	 0x00300000ULL );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 40 ] ),
	 0x00100000UL );

	/* Entry 1 at offset 48: Metadata table
	 */
	if( memory_copy(
	     &( data[ 48 ] ),
	     libvhdi_region_type_identifier_metadata_table,
	     16 ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( data[ 64 ] ),
	 0x00200000ULL );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 72 ] ),
	 0x00100000UL );

	if( libvhdi_checksum_calculate_crc32(
	     &checksum,
	     data,
	     total_size,
	     0,
	     NULL ) != 1 )
	{
		memory_free(
		 data );

		return( NULL );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 4 ] ),
	 checksum );

	*data_size = total_size;

	return( data );
}

/* Tests the libvhdi_region_table_initialize function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_region_table_initialize(
     void )
{
	libcerror_error_t *error             = NULL;
	libvhdi_region_table_t *region_table = NULL;
	int result                           = 0;

#if defined( HAVE_VHDI_TEST_MEMORY )
	int number_of_malloc_fail_tests      = 2;
	int number_of_memset_fail_tests      = 1;
	int test_number                      = 0;
#endif

	/* Test regular cases
	 */
	result = libvhdi_region_table_initialize(
	          &region_table,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "region_table",
	 region_table );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvhdi_region_table_free(
	          &region_table,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "region_table",
	 region_table );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvhdi_region_table_initialize(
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

	region_table = (libvhdi_region_table_t *) 0x12345678UL;

	result = libvhdi_region_table_initialize(
	          &region_table,
	          &error );

	region_table = NULL;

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
		/* Test libvhdi_region_table_initialize with malloc failing
		 */
		vhdi_test_malloc_attempts_before_fail = test_number;

		result = libvhdi_region_table_initialize(
		          &region_table,
		          &error );

		if( vhdi_test_malloc_attempts_before_fail != -1 )
		{
			vhdi_test_malloc_attempts_before_fail = -1;

			if( region_table != NULL )
			{
				libvhdi_region_table_free(
				 &region_table,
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
			 "region_table",
			 region_table );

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
		/* Test libvhdi_region_table_initialize with memset failing
		 */
		vhdi_test_memset_attempts_before_fail = test_number;

		result = libvhdi_region_table_initialize(
		          &region_table,
		          &error );

		if( vhdi_test_memset_attempts_before_fail != -1 )
		{
			vhdi_test_memset_attempts_before_fail = -1;

			if( region_table != NULL )
			{
				libvhdi_region_table_free(
				 &region_table,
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
			 "region_table",
			 region_table );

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
	if( region_table != NULL )
	{
		libvhdi_region_table_free(
		 &region_table,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvhdi_region_table_free function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_region_table_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvhdi_region_table_free(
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

/* Tests the libvhdi_region_table_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_region_table_read_file_io_handle(
     void )
{
	libbfio_handle_t *file_io_handle     = NULL;
	libcerror_error_t *error             = NULL;
	libvhdi_region_table_t *region_table = NULL;
	uint8_t *data                        = NULL;
	size_t data_size                     = 0;
	int result                           = 0;

#if defined( HAVE_VHDI_TEST_MEMORY )
	int number_of_malloc_fail_tests      = 5;
	int test_number                      = 0;
#endif

	/* Initialize test
	 */
	data = vhdi_test_region_table_generate_data(
	        &data_size );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	result = libvhdi_region_table_initialize(
	          &region_table,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vhdi_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          data_size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libvhdi_region_table_read_file_io_handle(
	          NULL,
	          file_io_handle,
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

	result = libvhdi_region_table_read_file_io_handle(
	          region_table,
	          NULL,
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

	result = libvhdi_region_table_read_file_io_handle(
	          region_table,
	          file_io_handle,
	          -1,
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

	/* Invalid header signature
	 */
	data[ 0 ] = 'X';

	result = libvhdi_region_table_read_file_io_handle(
	          region_table,
	          file_io_handle,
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

	data[ 0 ] = 'r';

	/* Checksum mismatch
	 */
	data[ 4 ] ^= 0xff;

	result = libvhdi_region_table_read_file_io_handle(
	          region_table,
	          file_io_handle,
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

	data[ 4 ] ^= 0xff;

#if defined( HAVE_VHDI_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		vhdi_test_malloc_attempts_before_fail = test_number;

		result = libvhdi_region_table_read_file_io_handle(
		          region_table,
		          file_io_handle,
		          0,
		          &error );

		if( vhdi_test_malloc_attempts_before_fail != -1 )
		{
			vhdi_test_malloc_attempts_before_fail = -1;

			libvhdi_region_table_free(
			 &region_table,
			 NULL );

			result = libvhdi_region_table_initialize(
			          &region_table,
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
	result = libvhdi_region_table_read_file_io_handle(
	          region_table,
	          file_io_handle,
	          0,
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
	result = libvhdi_region_table_read_file_io_handle(
	          region_table,
	          file_io_handle,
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
	result = vhdi_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libvhdi_region_table_free(
	          &region_table,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( region_table != NULL )
	{
		libvhdi_region_table_free(
		 &region_table,
		 NULL );
	}
	if( data != NULL )
	{
		memory_free(
		 data );
	}
	return( 0 );
}

/* Tests the libvhdi_region_table_get_entry_by_type_identifier function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_region_table_get_entry_by_type_identifier(
     void )
{
	uint8_t unknown_identifier[ 16 ] = {
		0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff };

	libbfio_handle_t *file_io_handle     = NULL;
	libcerror_error_t *error             = NULL;
	libvhdi_region_table_t *region_table = NULL;
	libvhdi_region_table_entry_t *entry  = NULL;
	uint8_t *data                        = NULL;
	size_t data_size                     = 0;
	int result                           = 0;

	/* Initialize test
	 */
	data = vhdi_test_region_table_generate_data(
	        &data_size );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	result = libvhdi_region_table_initialize(
	          &region_table,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vhdi_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          data_size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvhdi_region_table_read_file_io_handle(
	          region_table,
	          file_io_handle,
	          0,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libvhdi_region_table_get_entry_by_type_identifier(
	          region_table,
	          libvhdi_region_type_identifier_block_allocation_table,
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

	result = libvhdi_region_table_get_entry_by_type_identifier(
	          region_table,
	          libvhdi_region_type_identifier_metadata_table,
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

	result = libvhdi_region_table_get_entry_by_type_identifier(
	          region_table,
	          unknown_identifier,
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
	result = libvhdi_region_table_get_entry_by_type_identifier(
	          NULL,
	          libvhdi_region_type_identifier_block_allocation_table,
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

	result = libvhdi_region_table_get_entry_by_type_identifier(
	          region_table,
	          NULL,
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

	result = libvhdi_region_table_get_entry_by_type_identifier(
	          region_table,
	          libvhdi_region_type_identifier_block_allocation_table,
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
	result = vhdi_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libvhdi_region_table_free(
	          &region_table,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( region_table != NULL )
	{
		libvhdi_region_table_free(
		 &region_table,
		 NULL );
	}
	if( data != NULL )
	{
		memory_free(
		 data );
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
	 "libvhdi_region_table_initialize",
	 vhdi_test_region_table_initialize );

	VHDI_TEST_RUN(
	 "libvhdi_region_table_free",
	 vhdi_test_region_table_free );

	VHDI_TEST_RUN(
	 "libvhdi_region_table_read_file_io_handle",
	 vhdi_test_region_table_read_file_io_handle );

	VHDI_TEST_RUN(
	 "libvhdi_region_table_get_entry_by_type_identifier",
	 vhdi_test_region_table_get_entry_by_type_identifier );

#endif /* defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
