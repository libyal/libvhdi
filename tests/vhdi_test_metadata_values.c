/*
 * Library metadata_values type test program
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

#include "../libvhdi/libvhdi_definitions.h"
#include "../libvhdi/libvhdi_metadata_item_identifier.h"
#include "../libvhdi/libvhdi_metadata_table_entry.h"
#include "../libvhdi/libvhdi_metadata_values.h"

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )

/* Generates a parent locator buffer with optional parent_linkage and a path key
 * Returns a newly allocated buffer if successful or NULL on error
 */
static uint8_t *vhdi_test_metadata_values_generate_parent_locator_data(
                 const char *path_key,
                 const char *path_value,
                 int include_linkage,
                 size_t *data_size )
{
	uint8_t type_indicator[ 16 ] = {
		0xb7, 0xef, 0x4a, 0xb0, 0x9e, 0xd1, 0x81, 0x4a, 0xb7, 0x89, 0x25, 0xb8, 0xe9, 0x44, 0x59, 0x13 };

	const char *linkage_key   = "parent_linkage";
	const char *linkage_value = "{01234567-89ab-cdef-0123-456789abcdef}";
	uint8_t *data             = NULL;
	size_t char_index         = 0;
	size_t data_offset        = 0;
	size_t entry_offset       = 20;
	size_t key_len            = 0;
	size_t total_size         = 512;
	size_t val_len            = 0;
	uint16_t entry_count      = 0;

	if( data_size == NULL )
	{
		return( NULL );
	}
	if( include_linkage != 0 )
	{
		entry_count++;
	}
	if( ( path_key != NULL )
	 && ( path_value != NULL ) )
	{
		entry_count++;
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
	if( memory_copy(
	     data,
	     type_indicator,
	     16 ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( data[ 18 ] ),
	 entry_count );

	data_offset = 20 + ( (size_t) entry_count * 12 );

	if( include_linkage != 0 )
	{
		key_len = 14;
		val_len = 38;

		byte_stream_copy_from_uint32_little_endian(
		 &( data[ entry_offset ] ),
		 (uint32_t) data_offset );
		byte_stream_copy_from_uint32_little_endian(
		 &( data[ entry_offset + 4 ] ),
		 (uint32_t) ( data_offset + ( key_len * 2 ) ) );
		byte_stream_copy_from_uint16_little_endian(
		 &( data[ entry_offset + 8 ] ),
		 (uint16_t) ( key_len * 2 ) );
		byte_stream_copy_from_uint16_little_endian(
		 &( data[ entry_offset + 10 ] ),
		 (uint16_t) ( val_len * 2 ) );

		entry_offset += 12;

		for( char_index = 0;
		     char_index < key_len;
		     char_index++ )
		{
			data[ data_offset ]     = (uint8_t) linkage_key[ char_index ];
			data[ data_offset + 1 ] = 0;
			data_offset            += 2;
		}
		for( char_index = 0;
		     char_index < val_len;
		     char_index++ )
		{
			data[ data_offset ]     = (uint8_t) linkage_value[ char_index ];
			data[ data_offset + 1 ] = 0;
			data_offset            += 2;
		}
	}
	if( ( path_key != NULL )
	 && ( path_value != NULL ) )
	{
		key_len = 0;
		val_len = 0;

		while( path_key[ key_len ] != 0 )
		{
			key_len++;
		}
		while( path_value[ val_len ] != 0 )
		{
			val_len++;
		}
		byte_stream_copy_from_uint32_little_endian(
		 &( data[ entry_offset ] ),
		 (uint32_t) data_offset );
		byte_stream_copy_from_uint32_little_endian(
		 &( data[ entry_offset + 4 ] ),
		 (uint32_t) ( data_offset + ( key_len * 2 ) ) );
		byte_stream_copy_from_uint16_little_endian(
		 &( data[ entry_offset + 8 ] ),
		 (uint16_t) ( key_len * 2 ) );
		byte_stream_copy_from_uint16_little_endian(
		 &( data[ entry_offset + 10 ] ),
		 (uint16_t) ( val_len * 2 ) );

		for( char_index = 0;
		     char_index < key_len;
		     char_index++ )
		{
			data[ data_offset ]     = (uint8_t) path_key[ char_index ];
			data[ data_offset + 1 ] = 0;
			data_offset            += 2;
		}
		for( char_index = 0;
		     char_index < val_len;
		     char_index++ )
		{
			data[ data_offset ]     = (uint8_t) path_value[ char_index ];
			data[ data_offset + 1 ] = 0;
			data_offset            += 2;
		}
	}
	*data_size = data_offset;

	return( data );
}

/* Generates a 128 KiB metadata region with a valid metadata table and 6 items
 * Returns a newly allocated buffer if successful or NULL on error
 */
static uint8_t *vhdi_test_metadata_values_generate_region_data(
                 size_t *data_size )
{
	uint8_t vdisk_guid[ 16 ] = {
		0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10 };

	uint8_t *data               = NULL;
	uint8_t *parent_locator_buf = NULL;
	size_t parent_locator_size  = 0;
	size_t total_size           = 128 * 1024;
	uint32_t item_offset        = 64 * 1024;

	if( data_size == NULL )
	{
		return( NULL );
	}
	parent_locator_buf = vhdi_test_metadata_values_generate_parent_locator_data(
	                      "absolute_win32_path",
	                      "C:\\parent.vhdx",
	                      1,
	                      &parent_locator_size );

	if( parent_locator_buf == NULL )
	{
		return( NULL );
	}
	data = (uint8_t *) memory_allocate(
	                    total_size );

	if( data == NULL )
	{
		memory_free(
		 parent_locator_buf );

		return( NULL );
	}
	if( memory_set(
	     data,
	     0,
	     total_size ) == NULL )
	{
		memory_free(
		 parent_locator_buf );
		memory_free(
		 data );

		return( NULL );
	}
	if( memory_copy(
	     data,
	     "metadata",
	     8 ) == NULL )
	{
		memory_free(
		 parent_locator_buf );
		memory_free(
		 data );

		return( NULL );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( data[ 10 ] ),
	 6 );

	/* Entry 0: file parameters (block_size=2MiB, flags=2 differential)
	 */
	if( memory_copy(
	     &( data[ 32 ] ),
	     libvhdi_metadata_item_identifier_file_parameters,
	     16 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 48 ] ),
	 item_offset );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 52 ] ),
	 8 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ item_offset ] ),
	 2 * 1024 * 1024 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ item_offset + 4 ] ),
	 2 );
	item_offset += 16;

	/* Entry 1: virtual disk size (16 MiB)
	 */
	if( memory_copy(
	     &( data[ 64 ] ),
	     libvhdi_metadata_item_identifier_virtual_disk_size,
	     16 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 80 ] ),
	 item_offset );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 84 ] ),
	 8 );
	byte_stream_copy_from_uint64_little_endian(
	 &( data[ item_offset ] ),
	 (uint64_t) ( 16 * 1024 * 1024 ) );
	item_offset += 16;

	/* Entry 2: virtual disk identifier
	 */
	if( memory_copy(
	     &( data[ 96 ] ),
	     libvhdi_metadata_item_identifier_virtual_disk_identifier,
	     16 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 112 ] ),
	 item_offset );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 116 ] ),
	 16 );
	if( memory_copy(
	     &( data[ item_offset ] ),
	     vdisk_guid,
	     16 ) == NULL )
	{
		goto on_error;
	}
	item_offset += 16;

	/* Entry 3: logical sector size (512)
	 */
	if( memory_copy(
	     &( data[ 128 ] ),
	     libvhdi_metadata_item_identifier_logical_sector_size,
	     16 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 144 ] ),
	 item_offset );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 148 ] ),
	 4 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ item_offset ] ),
	 512 );
	item_offset += 16;

	/* Entry 4: physical sector size (4096)
	 */
	if( memory_copy(
	     &( data[ 160 ] ),
	     libvhdi_metadata_item_identifier_physical_sector_size,
	     16 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 176 ] ),
	 item_offset );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 180 ] ),
	 4 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ item_offset ] ),
	 4096 );
	item_offset += 16;

	/* Entry 5: parent locator
	 */
	if( memory_copy(
	     &( data[ 192 ] ),
	     libvhdi_metadata_item_identifier_parent_locator,
	     16 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 208 ] ),
	 item_offset );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 212 ] ),
	 (uint32_t) parent_locator_size );
	if( memory_copy(
	     &( data[ item_offset ] ),
	     parent_locator_buf,
	     parent_locator_size ) == NULL )
	{
		goto on_error;
	}
	memory_free(
	 parent_locator_buf );

	*data_size = total_size;

	return( data );

on_error:
	memory_free(
	 parent_locator_buf );
	memory_free(
	 data );

	return( NULL );
}

/* Tests the libvhdi_metadata_values_initialize function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_metadata_values_initialize(
     void )
{
	libcerror_error_t *error                   = NULL;
	libvhdi_metadata_values_t *metadata_values = NULL;
	int result                                 = 0;

#if defined( HAVE_VHDI_TEST_MEMORY )
	int number_of_malloc_fail_tests            = 1;
	int number_of_memset_fail_tests            = 1;
	int test_number                            = 0;
#endif

	/* Test regular cases
	 */
	result = libvhdi_metadata_values_initialize(
	          &metadata_values,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "metadata_values",
	 metadata_values );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvhdi_metadata_values_free(
	          &metadata_values,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "metadata_values",
	 metadata_values );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvhdi_metadata_values_initialize(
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

	metadata_values = (libvhdi_metadata_values_t *) 0x12345678UL;

	result = libvhdi_metadata_values_initialize(
	          &metadata_values,
	          &error );

	metadata_values = NULL;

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

		result = libvhdi_metadata_values_initialize(
		          &metadata_values,
		          &error );

		if( vhdi_test_malloc_attempts_before_fail != -1 )
		{
			vhdi_test_malloc_attempts_before_fail = -1;

			if( metadata_values != NULL )
			{
				libvhdi_metadata_values_free(
				 &metadata_values,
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
			 "metadata_values",
			 metadata_values );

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
		vhdi_test_memset_attempts_before_fail = test_number;

		result = libvhdi_metadata_values_initialize(
		          &metadata_values,
		          &error );

		if( vhdi_test_memset_attempts_before_fail != -1 )
		{
			vhdi_test_memset_attempts_before_fail = -1;

			if( metadata_values != NULL )
			{
				libvhdi_metadata_values_free(
				 &metadata_values,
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
			 "metadata_values",
			 metadata_values );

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
	if( metadata_values != NULL )
	{
		libvhdi_metadata_values_free(
		 &metadata_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvhdi_metadata_values_free function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_metadata_values_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvhdi_metadata_values_free(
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

/* Tests the libvhdi_metadata_values_read_parent_locator_item_data function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_metadata_values_read_parent_locator_item_data(
     void )
{
	libcerror_error_t *error                   = NULL;
	libvhdi_metadata_values_t *metadata_values = NULL;
	uint8_t *data                              = NULL;
	size_t data_size                           = 0;
	int result                                 = 0;

	/* Test volume_path fallback
	 */
	data = vhdi_test_metadata_values_generate_parent_locator_data(
	        "volume_path",
	        "\\\\?\\Volume{0}\\base.vhdx",
	        1,
	        &data_size );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	result = libvhdi_metadata_values_initialize(
	          &metadata_values,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvhdi_metadata_values_read_parent_locator_item_data(
	          metadata_values,
	          data,
	          data_size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test parent_filename already set
	 */
	result = libvhdi_metadata_values_read_parent_locator_item_data(
	          metadata_values,
	          data,
	          data_size,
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

	memory_free(
	 data );
	data = NULL;

	result = libvhdi_metadata_values_free(
	          &metadata_values,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test relative_path fallback
	 */
	data = vhdi_test_metadata_values_generate_parent_locator_data(
	        "relative_path",
	        "base.vhdx",
	        0,
	        &data_size );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	result = libvhdi_metadata_values_initialize(
	          &metadata_values,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvhdi_metadata_values_read_parent_locator_item_data(
	          metadata_values,
	          data,
	          data_size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "metadata_values->parent_filename",
	 metadata_values->parent_filename );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 data );
	data = NULL;

	result = libvhdi_metadata_values_free(
	          &metadata_values,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libvhdi_metadata_values_initialize(
	          &metadata_values,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvhdi_metadata_values_read_parent_locator_item_data(
	          NULL,
	          data,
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

	result = libvhdi_metadata_values_read_parent_locator_item_data(
	          metadata_values,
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

	result = libvhdi_metadata_values_free(
	          &metadata_values,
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
	if( metadata_values != NULL )
	{
		libvhdi_metadata_values_free(
		 &metadata_values,
		 NULL );
	}
	if( data != NULL )
	{
		memory_free(
		 data );
	}
	return( 0 );
}

/* Tests the libvhdi_metadata_values_read_item_data function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_metadata_values_read_item_data(
     void )
{
	uint8_t item_data[ 16 ];

	libcerror_error_t *error                   = NULL;
	libvhdi_metadata_table_entry_t *entry      = NULL;
	libvhdi_metadata_values_t *metadata_values = NULL;
	void *memcpy_result                        = NULL;
	void *memset_result                        = NULL;
	int result                                 = 0;

	/* Initialize test
	 */
	result = libvhdi_metadata_values_initialize(
	          &metadata_values,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvhdi_metadata_table_entry_initialize(
	          &entry,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memset_result = memory_set(
	                 item_data,
	                 0,
	                 16 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Test error cases: NULL arguments and invalid data_size
	 */
	result = libvhdi_metadata_values_read_item_data(
	          NULL,
	          entry,
	          item_data,
	          8,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_metadata_values_read_item_data(
	          metadata_values,
	          NULL,
	          item_data,
	          8,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_metadata_values_read_item_data(
	          metadata_values,
	          entry,
	          NULL,
	          8,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_metadata_values_read_item_data(
	          metadata_values,
	          entry,
	          item_data,
	          0,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test file_parameters: flags 0 (dynamic), 1 (fixed), 2 (diff), 3 (invalid), bad sizes/block_size
	 */
	memcpy_result = memory_copy(
	                 entry->item_identifier,
	                 libvhdi_metadata_item_identifier_file_parameters,
	                 16 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	entry->item_size = 4;

	result = libvhdi_metadata_values_read_item_data(
	          metadata_values,
	          entry,
	          item_data,
	          4,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	entry->item_size = 8;

	/* Block size too small
	 */
	byte_stream_copy_from_uint32_little_endian(
	 item_data,
	 512 );
	byte_stream_copy_from_uint32_little_endian(
	 &( item_data[ 4 ] ),
	 0 );

	result = libvhdi_metadata_values_read_item_data(
	          metadata_values,
	          entry,
	          item_data,
	          8,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Block size not multiple of 512
	 */
	byte_stream_copy_from_uint32_little_endian(
	 item_data,
	 ( 1024 * 1024 ) + 1 );

	result = libvhdi_metadata_values_read_item_data(
	          metadata_values,
	          entry,
	          item_data,
	          8,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Valid dynamic (flags=0), fixed (flags=1), differential (flags=2), unsupported (flags=3)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 item_data,
	 2 * 1024 * 1024 );

	byte_stream_copy_from_uint32_little_endian(
	 &( item_data[ 4 ] ),
	 0 );

	result = libvhdi_metadata_values_read_item_data(
	          metadata_values,
	          entry,
	          item_data,
	          8,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_EQUAL_UINT32(
	 "metadata_values->disk_type",
	 metadata_values->disk_type,
	 LIBVHDI_DISK_TYPE_DYNAMIC );

	byte_stream_copy_from_uint32_little_endian(
	 &( item_data[ 4 ] ),
	 1 );

	result = libvhdi_metadata_values_read_item_data(
	          metadata_values,
	          entry,
	          item_data,
	          8,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_EQUAL_UINT32(
	 "metadata_values->disk_type",
	 metadata_values->disk_type,
	 LIBVHDI_DISK_TYPE_FIXED );

	byte_stream_copy_from_uint32_little_endian(
	 &( item_data[ 4 ] ),
	 3 );

	result = libvhdi_metadata_values_read_item_data(
	          metadata_values,
	          entry,
	          item_data,
	          8,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test logical_sector_size errors
	 */
	memcpy_result = memory_copy(
	                 entry->item_identifier,
	                 libvhdi_metadata_item_identifier_logical_sector_size,
	                 16 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	entry->item_size = 8;

	result = libvhdi_metadata_values_read_item_data(
	          metadata_values,
	          entry,
	          item_data,
	          8,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	entry->item_size = 4;
	byte_stream_copy_from_uint32_little_endian(
	 item_data,
	 1024 );

	result = libvhdi_metadata_values_read_item_data(
	          metadata_values,
	          entry,
	          item_data,
	          4,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test physical_sector_size errors
	 */
	memcpy_result = memory_copy(
	                 entry->item_identifier,
	                 libvhdi_metadata_item_identifier_physical_sector_size,
	                 16 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	entry->item_size = 8;

	result = libvhdi_metadata_values_read_item_data(
	          metadata_values,
	          entry,
	          item_data,
	          8,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	entry->item_size = 4;
	byte_stream_copy_from_uint32_little_endian(
	 item_data,
	 1024 );

	result = libvhdi_metadata_values_read_item_data(
	          metadata_values,
	          entry,
	          item_data,
	          4,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test virtual_disk_identifier bad size
	 */
	memcpy_result = memory_copy(
	                 entry->item_identifier,
	                 libvhdi_metadata_item_identifier_virtual_disk_identifier,
	                 16 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	entry->item_size = 8;

	result = libvhdi_metadata_values_read_item_data(
	          metadata_values,
	          entry,
	          item_data,
	          8,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test virtual_disk_size bad size
	 */
	memcpy_result = memory_copy(
	                 entry->item_identifier,
	                 libvhdi_metadata_item_identifier_virtual_disk_size,
	                 16 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	entry->item_size = 4;

	result = libvhdi_metadata_values_read_item_data(
	          metadata_values,
	          entry,
	          item_data,
	          4,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test parent_locator bad data
	 */
	memcpy_result = memory_copy(
	                 entry->item_identifier,
	                 libvhdi_metadata_item_identifier_parent_locator,
	                 16 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	entry->item_size = 8;

	result = libvhdi_metadata_values_read_item_data(
	          metadata_values,
	          entry,
	          item_data,
	          8,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libvhdi_metadata_table_entry_free(
	          &entry,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvhdi_metadata_values_free(
	          &metadata_values,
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
	if( entry != NULL )
	{
		libvhdi_metadata_table_entry_free(
		 &entry,
		 NULL );
	}
	if( metadata_values != NULL )
	{
		libvhdi_metadata_values_free(
		 &metadata_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvhdi_metadata_values_read_file_io_handle and getters
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_metadata_values_read_file_io_handle(
     void )
{
	uint8_t guid_data[ 16 ];
	uint8_t utf8_string[ 64 ];
	uint16_t utf16_string[ 64 ];

	libbfio_handle_t *file_io_handle           = NULL;
	libcerror_error_t *error                   = NULL;
	libvhdi_metadata_values_t *metadata_values = NULL;
	uint8_t *data                              = NULL;
	size_t data_size                           = 0;
	size_t utf8_string_size                    = 0;
	size_t utf16_string_size                   = 0;
	int result                                 = 0;

	/* Initialize test
	 */
	data = vhdi_test_metadata_values_generate_region_data(
	        &data_size );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	result = libvhdi_metadata_values_initialize(
	          &metadata_values,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test parent filename getters before reading (returns 0)
	 */
	result = libvhdi_metadata_values_get_utf8_parent_filename_size(
	          metadata_values,
	          &utf8_string_size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libvhdi_metadata_values_get_utf8_parent_filename(
	          metadata_values,
	          utf8_string,
	          64,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libvhdi_metadata_values_get_utf16_parent_filename_size(
	          metadata_values,
	          &utf16_string_size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libvhdi_metadata_values_get_utf16_parent_filename(
	          metadata_values,
	          utf16_string,
	          64,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = vhdi_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          data_size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases on read_file_io_handle
	 */
	result = libvhdi_metadata_values_read_file_io_handle(
	          NULL,
	          file_io_handle,
	          0,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_metadata_values_read_file_io_handle(
	          metadata_values,
	          NULL,
	          0,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test regular case
	 */
	result = libvhdi_metadata_values_read_file_io_handle(
	          metadata_values,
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

	VHDI_TEST_ASSERT_EQUAL_UINT32(
	 "metadata_values->disk_type",
	 metadata_values->disk_type,
	 LIBVHDI_DISK_TYPE_DIFFERENTIAL );

	VHDI_TEST_ASSERT_EQUAL_UINT32(
	 "metadata_values->logical_sector_size",
	 metadata_values->logical_sector_size,
	 512 );

	VHDI_TEST_ASSERT_EQUAL_UINT32(
	 "metadata_values->physical_sector_size",
	 metadata_values->physical_sector_size,
	 4096 );

	VHDI_TEST_ASSERT_EQUAL_UINT64(
	 "metadata_values->virtual_disk_size",
	 metadata_values->virtual_disk_size,
	 (uint64_t) ( 16 * 1024 * 1024 ) );

	/* Test getters: virtual disk identifier
	 */
	result = libvhdi_metadata_values_get_virtual_disk_identifier(
	          metadata_values,
	          guid_data,
	          16,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvhdi_metadata_values_get_virtual_disk_identifier(
	          NULL,
	          guid_data,
	          16,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_metadata_values_get_virtual_disk_identifier(
	          metadata_values,
	          NULL,
	          16,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_metadata_values_get_virtual_disk_identifier(
	          metadata_values,
	          guid_data,
	          8,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test getters: parent identifier
	 */
	result = libvhdi_metadata_values_get_parent_identifier(
	          metadata_values,
	          guid_data,
	          16,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvhdi_metadata_values_get_parent_identifier(
	          NULL,
	          guid_data,
	          16,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_metadata_values_get_parent_identifier(
	          metadata_values,
	          NULL,
	          16,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_metadata_values_get_parent_identifier(
	          metadata_values,
	          guid_data,
	          8,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test getters: UTF-8 parent filename
	 */
	result = libvhdi_metadata_values_get_utf8_parent_filename_size(
	          metadata_values,
	          &utf8_string_size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 15 );

	result = libvhdi_metadata_values_get_utf8_parent_filename(
	          metadata_values,
	          utf8_string,
	          64,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvhdi_metadata_values_get_utf8_parent_filename_size(
	          NULL,
	          &utf8_string_size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_metadata_values_get_utf8_parent_filename_size(
	          metadata_values,
	          NULL,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_metadata_values_get_utf8_parent_filename(
	          NULL,
	          utf8_string,
	          64,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_metadata_values_get_utf8_parent_filename(
	          metadata_values,
	          utf8_string,
	          1,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test getters: UTF-16 parent filename
	 */
	result = libvhdi_metadata_values_get_utf16_parent_filename_size(
	          metadata_values,
	          &utf16_string_size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 15 );

	result = libvhdi_metadata_values_get_utf16_parent_filename(
	          metadata_values,
	          utf16_string,
	          64,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvhdi_metadata_values_get_utf16_parent_filename_size(
	          NULL,
	          &utf16_string_size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_metadata_values_get_utf16_parent_filename_size(
	          metadata_values,
	          NULL,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_metadata_values_get_utf16_parent_filename(
	          NULL,
	          utf16_string,
	          64,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_metadata_values_get_utf16_parent_filename(
	          metadata_values,
	          utf16_string,
	          1,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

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

	result = libvhdi_metadata_values_free(
	          &metadata_values,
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
	if( metadata_values != NULL )
	{
		libvhdi_metadata_values_free(
		 &metadata_values,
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
	 "libvhdi_metadata_values_initialize",
	 vhdi_test_metadata_values_initialize );

	VHDI_TEST_RUN(
	 "libvhdi_metadata_values_free",
	 vhdi_test_metadata_values_free );

	VHDI_TEST_RUN(
	 "libvhdi_metadata_values_read_parent_locator_item_data",
	 vhdi_test_metadata_values_read_parent_locator_item_data );

	VHDI_TEST_RUN(
	 "libvhdi_metadata_values_read_item_data",
	 vhdi_test_metadata_values_read_item_data );

	VHDI_TEST_RUN(
	 "libvhdi_metadata_values_read_file_io_handle",
	 vhdi_test_metadata_values_read_file_io_handle );

#endif /* defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
