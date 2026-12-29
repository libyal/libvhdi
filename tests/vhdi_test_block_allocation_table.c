/*
 * Library block_allocation_table type test program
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

#include "../libvhdi/libvhdi_block_allocation_table.h"
#include "../libvhdi/libvhdi_block_descriptor.h"
#include "../libvhdi/libvhdi_definitions.h"
#include "../libvhdi/libvhdi_libfcache.h"
#include "../libvhdi/libvhdi_libfdata.h"

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )

/* Generates a VHDX block allocation table with interleaved sector bitmap entries
 * Returns a newly allocated buffer if successful or NULL on error
 */
static uint8_t *vhdi_test_block_allocation_table_generate_vhdx_data(
                 uint32_t number_of_chunks,
                 uint32_t entries_per_chunk,
                 size_t *data_size )
{
	uint8_t *data            = NULL;
	size_t total_size        = 0;
	uint64_t block_index     = 0;
	uint64_t table_entry     = 0;
	uint32_t bat_entry_index = 0;
	uint32_t chunk_index     = 0;
	uint32_t entry_index     = 0;

	if( data_size == NULL )
	{
		return( NULL );
	}
	total_size = (size_t) number_of_chunks * ( entries_per_chunk + 1 ) * 8;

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
	for( chunk_index = 0;
	     chunk_index < number_of_chunks;
	     chunk_index++ )
	{
		for( entry_index = 0;
		     entry_index < entries_per_chunk;
		     entry_index++ )
		{
			block_index     = ( (uint64_t) chunk_index * entries_per_chunk ) + entry_index;
			bat_entry_index = ( chunk_index * ( entries_per_chunk + 1 ) ) + entry_index;
			table_entry     = ( ( block_index + 1 ) << 20 ) | 6;

			byte_stream_copy_from_uint64_little_endian(
			 &( data[ (size_t) bat_entry_index * 8 ] ),
			 table_entry );
		}
	}
	*data_size = total_size;

	return( data );
}

/* Tests reading VHDX block descriptors across a chunk boundary
 * Returns 1 if successful or 0 if not
 */
static int vhdi_test_block_allocation_table_check_vhdx_chunks(
            uint32_t disk_type,
            uint32_t bytes_per_sector,
            uint32_t expected_entries_per_chunk )
{
	int test_indices[ 5 ];

	libbfio_handle_t *file_io_handle                         = NULL;
	libcerror_error_t *error                                 = NULL;
	libfcache_cache_t *block_descriptors_cache               = NULL;
	libfdata_vector_t *block_descriptors_vector              = NULL;
	libvhdi_block_allocation_table_t *block_allocation_table = NULL;
	libvhdi_block_descriptor_t *block_descriptor             = NULL;
	uint8_t *data                                            = NULL;
	size_t data_size                                         = 0;
	off64_t expected_file_offset                             = 0;
	uint32_t block_size                                      = 256 * 1024 * 1024;
	uint32_t number_of_chunks                                = 2;
	uint32_t number_of_entries                               = 0;
	int element_index                                        = 0;
	int result                                               = 0;
	int segment_index                                        = 0;
	int test_index                                           = 0;

	number_of_entries = number_of_chunks * expected_entries_per_chunk;

	data = vhdi_test_block_allocation_table_generate_vhdx_data(
	        number_of_chunks,
	        expected_entries_per_chunk,
	        &data_size );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	result = libvhdi_block_allocation_table_initialize(
	          &block_allocation_table,
	          number_of_entries,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "block_allocation_table",
	 block_allocation_table );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = vhdi_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          data_size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvhdi_block_allocation_table_read_file_io_handle(
	          block_allocation_table,
	          file_io_handle,
	          LIBVHDI_FILE_TYPE_VHDX,
	          disk_type,
	          0,
	          block_size,
	          bytes_per_sector,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_EQUAL_UINT32(
	 "block_allocation_table->entries_per_chunk",
	 block_allocation_table->entries_per_chunk,
	 expected_entries_per_chunk );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_vector_initialize(
	          &block_descriptors_vector,
	          (size64_t) block_size,
	          (intptr_t *) block_allocation_table,
	          NULL,
	          NULL,
	          (int (*)(intptr_t *, intptr_t *, libfdata_vector_t *, libfdata_cache_t *, int, int, off64_t, size64_t, uint32_t, uint8_t, libcerror_error_t **)) &libvhdi_block_allocation_table_read_element_data,
	          NULL,
	          LIBFDATA_DATA_HANDLE_FLAG_NON_MANAGED,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "block_descriptors_vector",
	 block_descriptors_vector );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_vector_append_segment(
	          block_descriptors_vector,
	          &segment_index,
	          0,
	          0,
	          (size64_t) number_of_entries * block_size,
	          0,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_initialize(
	          &block_descriptors_cache,
	          LIBVHDI_MAXIMUM_CACHE_ENTRIES_BLOCK_DESCRIPTORS,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "block_descriptors_cache",
	 block_descriptors_cache );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	test_indices[ 0 ] = 0;
	test_indices[ 1 ] = (int) expected_entries_per_chunk - 1;
	test_indices[ 2 ] = (int) expected_entries_per_chunk;
	test_indices[ 3 ] = (int) expected_entries_per_chunk + 1;
	test_indices[ 4 ] = (int) number_of_entries - 1;

	for( test_index = 0;
	     test_index < 5;
	     test_index++ )
	{
		element_index = test_indices[ test_index ];

		result = libfdata_vector_get_element_value_by_index(
		          block_descriptors_vector,
		          (intptr_t *) file_io_handle,
		          (libfdata_cache_t *) block_descriptors_cache,
		          element_index,
		          (intptr_t **) &block_descriptor,
		          0,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VHDI_TEST_ASSERT_IS_NOT_NULL(
		 "block_descriptor",
		 block_descriptor );

		VHDI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		VHDI_TEST_ASSERT_EQUAL_UINT8(
		 "block_descriptor->block_state",
		 block_descriptor->block_state,
		 6 );

		expected_file_offset = (off64_t) ( element_index + 1 ) * 1024 * 1024;

		VHDI_TEST_ASSERT_EQUAL_INT64(
		 "block_descriptor->file_offset",
		 block_descriptor->file_offset,
		 expected_file_offset );
	}
	/* Clean up
	 */
	result = libfcache_cache_free(
	          &block_descriptors_cache,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "block_descriptors_cache",
	 block_descriptors_cache );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_vector_free(
	          &block_descriptors_vector,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "block_descriptors_vector",
	 block_descriptors_vector );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = vhdi_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvhdi_block_allocation_table_free(
	          &block_allocation_table,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "block_allocation_table",
	 block_allocation_table );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( block_descriptors_cache != NULL )
	{
		libfcache_cache_free(
		 &block_descriptors_cache,
		 NULL );
	}
	if( block_descriptors_vector != NULL )
	{
		libfdata_vector_free(
		 &block_descriptors_vector,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( block_allocation_table != NULL )
	{
		libvhdi_block_allocation_table_free(
		 &block_allocation_table,
		 NULL );
	}
	if( data != NULL )
	{
		memory_free(
		 data );
	}
	return( 0 );
}

/* Tests the libvhdi_block_allocation_table_initialize function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_block_allocation_table_initialize(
     void )
{
	libcerror_error_t *error                                 = NULL;
	libvhdi_block_allocation_table_t *block_allocation_table = NULL;
	int result                                               = 0;

#if defined( HAVE_VHDI_TEST_MEMORY )
	int number_of_malloc_fail_tests                          = 1;
	int number_of_memset_fail_tests                          = 1;
	int test_number                                          = 0;
#endif

	/* Test regular cases
	 */
	result = libvhdi_block_allocation_table_initialize(
	          &block_allocation_table,
	          1,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "block_allocation_table",
	 block_allocation_table );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvhdi_block_allocation_table_free(
	          &block_allocation_table,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "block_allocation_table",
	 block_allocation_table );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvhdi_block_allocation_table_initialize(
	          NULL,
	          1,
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

	block_allocation_table = (libvhdi_block_allocation_table_t *) 0x12345678UL;

	result = libvhdi_block_allocation_table_initialize(
	          &block_allocation_table,
	          1,
	          &error );

	block_allocation_table = NULL;

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvhdi_block_allocation_table_initialize(
	          &block_allocation_table,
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

#if defined( HAVE_VHDI_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libvhdi_block_allocation_table_initialize with malloc failing
		 */
		vhdi_test_malloc_attempts_before_fail = test_number;

		result = libvhdi_block_allocation_table_initialize(
		          &block_allocation_table,
		          1,
		          &error );

		if( vhdi_test_malloc_attempts_before_fail != -1 )
		{
			vhdi_test_malloc_attempts_before_fail = -1;

			if( block_allocation_table != NULL )
			{
				libvhdi_block_allocation_table_free(
				 &block_allocation_table,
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
			 "block_allocation_table",
			 block_allocation_table );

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
		/* Test libvhdi_block_allocation_table_initialize with memset failing
		 */
		vhdi_test_memset_attempts_before_fail = test_number;

		result = libvhdi_block_allocation_table_initialize(
		          &block_allocation_table,
		          1,
		          &error );

		if( vhdi_test_memset_attempts_before_fail != -1 )
		{
			vhdi_test_memset_attempts_before_fail = -1;

			if( block_allocation_table != NULL )
			{
				libvhdi_block_allocation_table_free(
				 &block_allocation_table,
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
			 "block_allocation_table",
			 block_allocation_table );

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
	if( block_allocation_table != NULL )
	{
		libvhdi_block_allocation_table_free(
		 &block_allocation_table,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvhdi_block_allocation_table_free function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_block_allocation_table_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvhdi_block_allocation_table_free(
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

/* Tests the libvhdi_block_allocation_table_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_block_allocation_table_read_file_io_handle(
     void )
{
	libbfio_handle_t *file_io_handle                         = NULL;
	libcerror_error_t *error                                 = NULL;
	libvhdi_block_allocation_table_t *block_allocation_table = NULL;
	uint8_t *data                                            = NULL;
	size_t data_size                                         = 0;
	int result                                               = 0;

	/* Initialize test
	 */
	data = vhdi_test_block_allocation_table_generate_vhdx_data(
	        1,
	        16,
	        &data_size );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	result = libvhdi_block_allocation_table_initialize(
	          &block_allocation_table,
	          16,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "block_allocation_table",
	 block_allocation_table );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = vhdi_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          data_size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvhdi_block_allocation_table_read_file_io_handle(
	          block_allocation_table,
	          file_io_handle,
	          LIBVHDI_FILE_TYPE_VHDX,
	          LIBVHDI_DISK_TYPE_FIXED,
	          0,
	          256 * 1024 * 1024,
	          512,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_EQUAL_UINT32(
	 "block_allocation_table->entries_per_chunk",
	 block_allocation_table->entries_per_chunk,
	 16 );

	VHDI_TEST_ASSERT_EQUAL_SIZE(
	 "block_allocation_table->table_entry_size",
	 block_allocation_table->table_entry_size,
	 (size_t) 8 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvhdi_block_allocation_table_read_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBVHDI_FILE_TYPE_VHDX,
	          LIBVHDI_DISK_TYPE_FIXED,
	          0,
	          256 * 1024 * 1024,
	          512,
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

	result = libvhdi_block_allocation_table_read_file_io_handle(
	          block_allocation_table,
	          file_io_handle,
	          -1,
	          LIBVHDI_DISK_TYPE_FIXED,
	          0,
	          256 * 1024 * 1024,
	          512,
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

	result = libvhdi_block_allocation_table_read_file_io_handle(
	          block_allocation_table,
	          file_io_handle,
	          LIBVHDI_FILE_TYPE_VHDX,
	          LIBVHDI_DISK_TYPE_FIXED,
	          0,
	          0,
	          512,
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

	result = libvhdi_block_allocation_table_read_file_io_handle(
	          block_allocation_table,
	          file_io_handle,
	          LIBVHDI_FILE_TYPE_VHDX,
	          LIBVHDI_DISK_TYPE_FIXED,
	          0,
	          256 * 1024 * 1024,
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

	result = libvhdi_block_allocation_table_read_file_io_handle(
	          block_allocation_table,
	          file_io_handle,
	          LIBVHDI_FILE_TYPE_VHDX,
	          LIBVHDI_DISK_TYPE_FIXED,
	          0,
	          3 * 1024 * 1024,
	          512,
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

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvhdi_block_allocation_table_free(
	          &block_allocation_table,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "block_allocation_table",
	 block_allocation_table );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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
	if( block_allocation_table != NULL )
	{
		libvhdi_block_allocation_table_free(
		 &block_allocation_table,
		 NULL );
	}
	if( data != NULL )
	{
		memory_free(
		 data );
	}
	return( 0 );
}

/* Tests the libvhdi_block_allocation_table_read_element_data function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_block_allocation_table_read_element_data(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test fixed VHDX across the first chunk boundary (4 GiB at 512n)
	 */
	result = vhdi_test_block_allocation_table_check_vhdx_chunks(
	          LIBVHDI_DISK_TYPE_FIXED,
	          512,
	          16 );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test fixed VHDX across the first chunk boundary (32 GiB at 4Kn)
	 */
	result = vhdi_test_block_allocation_table_check_vhdx_chunks(
	          LIBVHDI_DISK_TYPE_FIXED,
	          4096,
	          128 );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test dynamic VHDX across the first chunk boundary (4 GiB at 512n)
	 */
	result = vhdi_test_block_allocation_table_check_vhdx_chunks(
	          LIBVHDI_DISK_TYPE_DYNAMIC,
	          512,
	          16 );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libvhdi_block_allocation_table_read_element_data(
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          0,
	          0,
	          0,
	          0,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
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
	 "libvhdi_block_allocation_table_initialize",
	 vhdi_test_block_allocation_table_initialize );

	VHDI_TEST_RUN(
	 "libvhdi_block_allocation_table_free",
	 vhdi_test_block_allocation_table_free );

	VHDI_TEST_RUN(
	 "libvhdi_block_allocation_table_read_file_io_handle",
	 vhdi_test_block_allocation_table_read_file_io_handle );

	VHDI_TEST_RUN(
	 "libvhdi_block_allocation_table_read_element_data",
	 vhdi_test_block_allocation_table_read_element_data );

#endif /* defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
