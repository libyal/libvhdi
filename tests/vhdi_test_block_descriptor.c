/*
 * Library block_descriptor type test program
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

#include "../libvhdi/libvhdi_block_descriptor.h"
#include "../libvhdi/libvhdi_definitions.h"
#include "../libvhdi/libvhdi_sector_range_descriptor.h"

uint8_t vhdi_test_block_descriptor_data1[ 256 ] = {
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xbf, 0xff, 0x3f, 0xf0, 0xc7, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x01, 0x80, 0x03, 0x00, 0xdf, 0xff,
	0xe7, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x03, 0x00, 0xfd, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x0f, 0x00, 0xf8,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff };

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )

/* Tests the libvhdi_block_descriptor_initialize function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_block_descriptor_initialize(
     void )
{
	libcerror_error_t *error                     = NULL;
	libvhdi_block_descriptor_t *block_descriptor = NULL;
	int result                                   = 0;

#if defined( HAVE_VHDI_TEST_MEMORY )
	int number_of_malloc_fail_tests              = 2;
	int number_of_memset_fail_tests              = 1;
	int test_number                              = 0;
#endif

	/* Test regular cases
	 */
	result = libvhdi_block_descriptor_initialize(
	          &block_descriptor,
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

	result = libvhdi_block_descriptor_free(
	          &block_descriptor,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "block_descriptor",
	 block_descriptor );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvhdi_block_descriptor_initialize(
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

	block_descriptor = (libvhdi_block_descriptor_t *) 0x12345678UL;

	result = libvhdi_block_descriptor_initialize(
	          &block_descriptor,
	          &error );

	block_descriptor = NULL;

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
		/* Test libvhdi_block_descriptor_initialize with malloc failing
		 */
		vhdi_test_malloc_attempts_before_fail = test_number;

		result = libvhdi_block_descriptor_initialize(
		          &block_descriptor,
		          &error );

		if( vhdi_test_malloc_attempts_before_fail != -1 )
		{
			vhdi_test_malloc_attempts_before_fail = -1;

			if( block_descriptor != NULL )
			{
				libvhdi_block_descriptor_free(
				 &block_descriptor,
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
			 "block_descriptor",
			 block_descriptor );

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
		/* Test libvhdi_block_descriptor_initialize with memset failing
		 */
		vhdi_test_memset_attempts_before_fail = test_number;

		result = libvhdi_block_descriptor_initialize(
		          &block_descriptor,
		          &error );

		if( vhdi_test_memset_attempts_before_fail != -1 )
		{
			vhdi_test_memset_attempts_before_fail = -1;

			if( block_descriptor != NULL )
			{
				libvhdi_block_descriptor_free(
				 &block_descriptor,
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
			 "block_descriptor",
			 block_descriptor );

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
	if( block_descriptor != NULL )
	{
		libvhdi_block_descriptor_free(
		 &block_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvhdi_block_descriptor_free function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_block_descriptor_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvhdi_block_descriptor_free(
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

/* Tests the libvhdi_block_descriptor_read_table_entry_data function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_block_descriptor_read_table_entry_data(
     void )
{
	uint8_t vhd_entry_allocated[ 4 ]   = { 0x00, 0x00, 0x00, 0x10 };
	uint8_t vhd_entry_unallocated[ 4 ] = { 0xff, 0xff, 0xff, 0xff };
	uint8_t vhdx_entry[ 8 ]            = { 0x06, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00 };

	libcerror_error_t *error                     = NULL;
	libvhdi_block_descriptor_t *block_descriptor = NULL;
	int result                                   = 0;

	/* Initialize test
	 */
	result = libvhdi_block_descriptor_initialize(
	          &block_descriptor,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases: VHD allocated
	 */
	result = libvhdi_block_descriptor_read_table_entry_data(
	          block_descriptor,
	          vhd_entry_allocated,
	          4,
	          LIBVHDI_FILE_TYPE_VHD,
	          512,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_EQUAL_INT64(
	 "block_descriptor->file_offset",
	 block_descriptor->file_offset,
	 (off64_t) ( 16 * 512 ) + 512 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases: VHD unallocated
	 */
	result = libvhdi_block_descriptor_read_table_entry_data(
	          block_descriptor,
	          vhd_entry_unallocated,
	          4,
	          LIBVHDI_FILE_TYPE_VHD,
	          512,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_EQUAL_INT64(
	 "block_descriptor->file_offset",
	 block_descriptor->file_offset,
	 (off64_t) -1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases: VHDX
	 */
	result = libvhdi_block_descriptor_read_table_entry_data(
	          block_descriptor,
	          vhdx_entry,
	          8,
	          LIBVHDI_FILE_TYPE_VHDX,
	          0,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_EQUAL_UINT8(
	 "block_descriptor->block_state",
	 block_descriptor->block_state,
	 6 );

	VHDI_TEST_ASSERT_EQUAL_INT64(
	 "block_descriptor->file_offset",
	 block_descriptor->file_offset,
	 (off64_t) 2 * 1024 * 1024 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvhdi_block_descriptor_read_table_entry_data(
	          NULL,
	          vhd_entry_allocated,
	          4,
	          LIBVHDI_FILE_TYPE_VHD,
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

	result = libvhdi_block_descriptor_read_table_entry_data(
	          block_descriptor,
	          NULL,
	          4,
	          LIBVHDI_FILE_TYPE_VHD,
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

	result = libvhdi_block_descriptor_read_table_entry_data(
	          block_descriptor,
	          vhd_entry_allocated,
	          4,
	          -1,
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

	result = libvhdi_block_descriptor_read_table_entry_data(
	          block_descriptor,
	          vhd_entry_allocated,
	          8,
	          LIBVHDI_FILE_TYPE_VHD,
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
	result = libvhdi_block_descriptor_free(
	          &block_descriptor,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( block_descriptor != NULL )
	{
		libvhdi_block_descriptor_free(
		 &block_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvhdi_block_descriptor_read_table_entry_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_block_descriptor_read_table_entry_file_io_handle(
     void )
{
	uint8_t entry_data[ 8 ] = { 0x06, 0x00, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00 };

	libbfio_handle_t *file_io_handle             = NULL;
	libcerror_error_t *error                     = NULL;
	libvhdi_block_descriptor_t *block_descriptor = NULL;
	int result                                   = 0;

	/* Initialize test
	 */
	result = libvhdi_block_descriptor_initialize(
	          &block_descriptor,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vhdi_test_open_file_io_handle(
	          &file_io_handle,
	          entry_data,
	          8,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libvhdi_block_descriptor_read_table_entry_file_io_handle(
	          block_descriptor,
	          file_io_handle,
	          LIBVHDI_FILE_TYPE_VHDX,
	          0,
	          0,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvhdi_block_descriptor_read_table_entry_file_io_handle(
	          block_descriptor,
	          file_io_handle,
	          LIBVHDI_FILE_TYPE_VHD,
	          0,
	          512,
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
	result = libvhdi_block_descriptor_read_table_entry_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBVHDI_FILE_TYPE_VHD,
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

	result = libvhdi_block_descriptor_read_table_entry_file_io_handle(
	          block_descriptor,
	          file_io_handle,
	          -1,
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

	result = libvhdi_block_descriptor_read_table_entry_file_io_handle(
	          block_descriptor,
	          NULL,
	          LIBVHDI_FILE_TYPE_VHD,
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

	result = libvhdi_block_descriptor_read_table_entry_file_io_handle(
	          block_descriptor,
	          file_io_handle,
	          LIBVHDI_FILE_TYPE_VHDX,
	          4,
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

	result = libvhdi_block_descriptor_free(
	          &block_descriptor,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( block_descriptor != NULL )
	{
		libvhdi_block_descriptor_free(
		 &block_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvhdi_block_descriptor_read_sector_bitmap_data function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_block_descriptor_read_sector_bitmap_data(
     void )
{
	uint8_t alternating_bitmap[ 256 ];

	libcerror_error_t *error                     = NULL;
	libvhdi_block_descriptor_t *block_descriptor = NULL;
	void *memset_result                          = NULL;
	int result                                   = 0;

	/* Initialize test
	 */
	result = libvhdi_block_descriptor_initialize(
	          &block_descriptor,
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

	/* Test regular cases (VHD)
	 */
	result = libvhdi_block_descriptor_read_sector_bitmap_data(
	          block_descriptor,
	          vhdi_test_block_descriptor_data1,
	          256,
	          LIBVHDI_FILE_TYPE_VHD,
	          512,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases (VHDX)
	 */
	result = libvhdi_block_descriptor_free(
	          &block_descriptor,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvhdi_block_descriptor_initialize(
	          &block_descriptor,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memset_result = memory_set(
	                 alternating_bitmap,
	                 0x00,
	                 256 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	alternating_bitmap[ 0 ] = 0x55;

	result = libvhdi_block_descriptor_read_sector_bitmap_data(
	          block_descriptor,
	          alternating_bitmap,
	          4,
	          LIBVHDI_FILE_TYPE_VHDX,
	          4096,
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
	result = libvhdi_block_descriptor_read_sector_bitmap_data(
	          NULL,
	          vhdi_test_block_descriptor_data1,
	          256,
	          LIBVHDI_FILE_TYPE_VHD,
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

	result = libvhdi_block_descriptor_read_sector_bitmap_data(
	          block_descriptor,
	          NULL,
	          256,
	          LIBVHDI_FILE_TYPE_VHD,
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

	result = libvhdi_block_descriptor_read_sector_bitmap_data(
	          block_descriptor,
	          vhdi_test_block_descriptor_data1,
	          (size_t) SSIZE_MAX + 1,
	          LIBVHDI_FILE_TYPE_VHD,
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

	result = libvhdi_block_descriptor_read_sector_bitmap_data(
	          block_descriptor,
	          vhdi_test_block_descriptor_data1,
	          0,
	          LIBVHDI_FILE_TYPE_VHD,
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

	result = libvhdi_block_descriptor_read_sector_bitmap_data(
	          block_descriptor,
	          vhdi_test_block_descriptor_data1,
	          256,
	          -1,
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

	result = libvhdi_block_descriptor_read_sector_bitmap_data(
	          block_descriptor,
	          vhdi_test_block_descriptor_data1,
	          256,
	          LIBVHDI_FILE_TYPE_VHD,
	          0xffffffffUL,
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
	result = libvhdi_block_descriptor_free(
	          &block_descriptor,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "block_descriptor",
	 block_descriptor );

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
	if( block_descriptor != NULL )
	{
		libvhdi_block_descriptor_free(
		 &block_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvhdi_block_descriptor_read_sector_bitmap_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_block_descriptor_read_sector_bitmap_file_io_handle(
     void )
{
	libbfio_handle_t *file_io_handle             = NULL;
	libcerror_error_t *error                     = NULL;
	libvhdi_block_descriptor_t *block_descriptor = NULL;
	int result                                   = 0;

#if defined( HAVE_VHDI_TEST_MEMORY )
	int number_of_malloc_fail_tests              = 2;
	int test_number                              = 0;
#endif

	/* Initialize test
	 */
	result = libvhdi_block_descriptor_initialize(
	          &block_descriptor,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vhdi_test_open_file_io_handle(
	          &file_io_handle,
	          vhdi_test_block_descriptor_data1,
	          256,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular case: file_offset == -1 (VHD unallocated)
	 */
	result = libvhdi_block_descriptor_read_sector_bitmap_file_io_handle(
	          block_descriptor,
	          file_io_handle,
	          LIBVHDI_FILE_TYPE_VHD,
	          -1,
	          2 * 1024 * 1024,
	          256,
	          512,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case: block_state == 6 (VHDX fully present)
	 */
	block_descriptor->block_state = 6;

	result = libvhdi_block_descriptor_read_sector_bitmap_file_io_handle(
	          block_descriptor,
	          file_io_handle,
	          LIBVHDI_FILE_TYPE_VHDX,
	          0,
	          2 * 1024 * 1024,
	          256,
	          512,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case: read bitmap from file IO handle
	 */
	block_descriptor->block_state = 7;

	result = libvhdi_block_descriptor_read_sector_bitmap_file_io_handle(
	          block_descriptor,
	          file_io_handle,
	          LIBVHDI_FILE_TYPE_VHD,
	          0,
	          2 * 1024 * 1024,
	          256,
	          512,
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
	result = libvhdi_block_descriptor_read_sector_bitmap_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBVHDI_FILE_TYPE_VHD,
	          0,
	          2 * 1024 * 1024,
	          256,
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

	result = libvhdi_block_descriptor_read_sector_bitmap_file_io_handle(
	          block_descriptor,
	          file_io_handle,
	          LIBVHDI_FILE_TYPE_VHD,
	          0,
	          2 * 1024 * 1024,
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

	result = libvhdi_block_descriptor_read_sector_bitmap_file_io_handle(
	          block_descriptor,
	          NULL,
	          LIBVHDI_FILE_TYPE_VHD,
	          0,
	          2 * 1024 * 1024,
	          256,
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

	result = libvhdi_block_descriptor_read_sector_bitmap_file_io_handle(
	          block_descriptor,
	          file_io_handle,
	          -1,
	          0,
	          2 * 1024 * 1024,
	          256,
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

#if defined( HAVE_VHDI_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		vhdi_test_malloc_attempts_before_fail = test_number;

		result = libvhdi_block_descriptor_read_sector_bitmap_file_io_handle(
		          block_descriptor,
		          file_io_handle,
		          LIBVHDI_FILE_TYPE_VHD,
		          0,
		          2 * 1024 * 1024,
		          256,
		          512,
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

	/* Clean up
	 */
	result = vhdi_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libvhdi_block_descriptor_free(
	          &block_descriptor,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( block_descriptor != NULL )
	{
		libvhdi_block_descriptor_free(
		 &block_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvhdi_block_descriptor_get_sector_range_descriptor_at_offset function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_block_descriptor_get_sector_range_descriptor_at_offset(
     void )
{
	libcerror_error_t *error                                   = NULL;
	libvhdi_block_descriptor_t *block_descriptor               = NULL;
	libvhdi_sector_range_descriptor_t *sector_range_descriptor = NULL;
	int result                                                 = 0;

	/* Initialize test
	 */
	result = libvhdi_block_descriptor_initialize(
	          &block_descriptor,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvhdi_block_descriptor_read_sector_bitmap_data(
	          block_descriptor,
	          vhdi_test_block_descriptor_data1,
	          256,
	          LIBVHDI_FILE_TYPE_VHD,
	          512,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libvhdi_block_descriptor_get_sector_range_descriptor_at_offset(
	          block_descriptor,
	          0,
	          &sector_range_descriptor,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "sector_range_descriptor",
	 sector_range_descriptor );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Offset beyond end of bitmap returns 0
	 */
	result = libvhdi_block_descriptor_get_sector_range_descriptor_at_offset(
	          block_descriptor,
	          256 * 8 * 512,
	          &sector_range_descriptor,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvhdi_block_descriptor_get_sector_range_descriptor_at_offset(
	          NULL,
	          0,
	          &sector_range_descriptor,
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
	result = libvhdi_block_descriptor_free(
	          &block_descriptor,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( block_descriptor != NULL )
	{
		libvhdi_block_descriptor_free(
		 &block_descriptor,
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
	 "libvhdi_block_descriptor_initialize",
	 vhdi_test_block_descriptor_initialize );

	VHDI_TEST_RUN(
	 "libvhdi_block_descriptor_free",
	 vhdi_test_block_descriptor_free );

	VHDI_TEST_RUN(
	 "libvhdi_block_descriptor_read_table_entry_data",
	 vhdi_test_block_descriptor_read_table_entry_data );

	VHDI_TEST_RUN(
	 "libvhdi_block_descriptor_read_table_entry_file_io_handle",
	 vhdi_test_block_descriptor_read_table_entry_file_io_handle );

	VHDI_TEST_RUN(
	 "libvhdi_block_descriptor_read_sector_bitmap_data",
	 vhdi_test_block_descriptor_read_sector_bitmap_data );

	VHDI_TEST_RUN(
	 "libvhdi_block_descriptor_read_sector_bitmap_file_io_handle",
	 vhdi_test_block_descriptor_read_sector_bitmap_file_io_handle );

	VHDI_TEST_RUN(
	 "libvhdi_block_descriptor_get_sector_range_descriptor_at_offset",
	 vhdi_test_block_descriptor_get_sector_range_descriptor_at_offset );

#endif /* defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
