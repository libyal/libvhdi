/*
 * Tools mount_handle type test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vhdi_test_getopt.h"
#include "vhdi_test_libcerror.h"
#include "vhdi_test_libvhdi.h"
#include "vhdi_test_macros.h"
#include "vhdi_test_memory.h"
#include "vhdi_test_unused.h"

#include "../vhditools/mount_file_entry.h"
#include "../vhditools/mount_handle.h"

/* Calculates a VHD ones-complement checksum over data
 */
static uint32_t vhdi_test_tools_mount_handle_calculate_vhd_checksum(
                 const uint8_t *data,
                 size_t data_size )
{
	size_t data_offset = 0;
	uint32_t checksum  = 0;

	for( data_offset = 0;
	     data_offset < data_size;
	     data_offset++ )
	{
		checksum += data[ data_offset ];
	}
	return( ~checksum );
}

/* Writes a minimal fixed VHD and a differential VHD referencing it
 * Returns 1 if successful or -1 on error
 */
static int vhdi_test_tools_mount_handle_write_vhd_pair(
            const char *parent_filename,
            const char *child_filename,
            const char *parent_basename )
{
	uint8_t child_guid[ 16 ] = {
		0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22 };
	uint8_t parent_guid[ 16 ] = {
		0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11 };

	FILE *file_stream   = NULL;
	uint8_t *data       = NULL;
	uint8_t *ddh        = NULL;
	uint8_t *footer     = NULL;
	size_t char_index   = 0;
	size_t child_size   = 512 + 1024 + 512 + 512;
	size_t parent_size  = 4096 + 512;
	size_t write_count  = 0;
	uint32_t checksum   = 0;

	/* Write fixed parent VHD
	 */
	data = (uint8_t *) memory_allocate(
	                    parent_size );

	if( data == NULL )
	{
		return( -1 );
	}
	if( memory_set(
	     data,
	     0,
	     parent_size ) == NULL )
	{
		goto on_error;
	}
	footer = &( data[ 4096 ] );

	if( memory_copy(
	     footer,
	     "conectix",
	     8 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint32_big_endian(
	 &( footer[ 8 ] ),
	 2 );
	byte_stream_copy_from_uint32_big_endian(
	 &( footer[ 12 ] ),
	 0x00010000UL );
	byte_stream_copy_from_uint64_big_endian(
	 &( footer[ 16 ] ),
	 (uint64_t) 0xffffffffffffffffULL );
	byte_stream_copy_from_uint64_big_endian(
	 &( footer[ 40 ] ),
	 (uint64_t) 4096 );
	byte_stream_copy_from_uint64_big_endian(
	 &( footer[ 48 ] ),
	 (uint64_t) 4096 );
	byte_stream_copy_from_uint32_big_endian(
	 &( footer[ 60 ] ),
	 LIBVHDI_DISK_TYPE_FIXED );

	if( memory_copy(
	     &( footer[ 68 ] ),
	     parent_guid,
	     16 ) == NULL )
	{
		goto on_error;
	}
	checksum = vhdi_test_tools_mount_handle_calculate_vhd_checksum(
	            footer,
	            512 );

	byte_stream_copy_from_uint32_big_endian(
	 &( footer[ 64 ] ),
	 checksum );

	file_stream = file_stream_open(
	               parent_filename,
	               FILE_STREAM_BINARY_OPEN_WRITE );

	if( file_stream == NULL )
	{
		goto on_error;
	}
	write_count = file_stream_write(
	               file_stream,
	               data,
	               parent_size );

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		file_stream = NULL;

		goto on_error;
	}
	file_stream = NULL;

	memory_free(
	 data );
	data = NULL;

	if( write_count != parent_size )
	{
		return( -1 );
	}
	/* Write differential child VHD
	 */
	data = (uint8_t *) memory_allocate(
	                    child_size );

	if( data == NULL )
	{
		return( -1 );
	}
	if( memory_set(
	     data,
	     0,
	     child_size ) == NULL )
	{
		goto on_error;
	}
	footer = data;

	if( memory_copy(
	     footer,
	     "conectix",
	     8 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint32_big_endian(
	 &( footer[ 8 ] ),
	 2 );
	byte_stream_copy_from_uint32_big_endian(
	 &( footer[ 12 ] ),
	 0x00010000UL );
	byte_stream_copy_from_uint64_big_endian(
	 &( footer[ 16 ] ),
	 (uint64_t) 512 );
	byte_stream_copy_from_uint64_big_endian(
	 &( footer[ 40 ] ),
	 (uint64_t) 4096 );
	byte_stream_copy_from_uint64_big_endian(
	 &( footer[ 48 ] ),
	 (uint64_t) 4096 );
	byte_stream_copy_from_uint32_big_endian(
	 &( footer[ 60 ] ),
	 LIBVHDI_DISK_TYPE_DIFFERENTIAL );

	if( memory_copy(
	     &( footer[ 68 ] ),
	     child_guid,
	     16 ) == NULL )
	{
		goto on_error;
	}
	checksum = vhdi_test_tools_mount_handle_calculate_vhd_checksum(
	            footer,
	            512 );

	byte_stream_copy_from_uint32_big_endian(
	 &( footer[ 64 ] ),
	 checksum );

	if( memory_copy(
	     &( data[ child_size - 512 ] ),
	     footer,
	     512 ) == NULL )
	{
		goto on_error;
	}
	ddh = &( data[ 512 ] );

	if( memory_copy(
	     ddh,
	     "cxsparse",
	     8 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint64_big_endian(
	 &( ddh[ 8 ] ),
	 (uint64_t) 0xffffffffffffffffULL );
	byte_stream_copy_from_uint64_big_endian(
	 &( ddh[ 16 ] ),
	 (uint64_t) 1536 );
	byte_stream_copy_from_uint32_big_endian(
	 &( ddh[ 24 ] ),
	 0x00010000UL );
	byte_stream_copy_from_uint32_big_endian(
	 &( ddh[ 28 ] ),
	 1 );
	byte_stream_copy_from_uint32_big_endian(
	 &( ddh[ 32 ] ),
	 4096 );

	if( memory_copy(
	     &( ddh[ 40 ] ),
	     parent_guid,
	     16 ) == NULL )
	{
		goto on_error;
	}
	for( char_index = 0;
	     parent_basename[ char_index ] != 0;
	     char_index++ )
	{
		ddh[ 64 + ( char_index * 2 ) ]     = 0;
		ddh[ 64 + ( char_index * 2 ) + 1 ] = (uint8_t) parent_basename[ char_index ];
	}
	checksum = vhdi_test_tools_mount_handle_calculate_vhd_checksum(
	            ddh,
	            1024 );

	byte_stream_copy_from_uint32_big_endian(
	 &( ddh[ 36 ] ),
	 checksum );

	byte_stream_copy_from_uint32_big_endian(
	 &( data[ 1536 ] ),
	 0xffffffffUL );

	file_stream = file_stream_open(
	               child_filename,
	               FILE_STREAM_BINARY_OPEN_WRITE );

	if( file_stream == NULL )
	{
		goto on_error;
	}
	write_count = file_stream_write(
	               file_stream,
	               data,
	               child_size );

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		file_stream = NULL;

		goto on_error;
	}
	file_stream = NULL;

	memory_free(
	 data );

	if( write_count != child_size )
	{
		return( -1 );
	}
	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	if( data != NULL )
	{
		memory_free(
		 data );
	}
	return( -1 );
}

/* Tests the mount_handle_initialize and mount_handle_free functions
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_tools_mount_handle_initialize_free(
     void )
{
	libcerror_error_t *error        = NULL;
	mount_handle_t *mount_handle    = NULL;
	int result                      = 0;

#if defined( HAVE_VHDI_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "mount_handle",
	 mount_handle );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = mount_handle_initialize(
	          NULL,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	mount_handle = (mount_handle_t *) 0x12345678UL;

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	mount_handle = NULL;

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_free(
	          NULL,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_VHDI_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		vhdi_test_malloc_attempts_before_fail = test_number;

		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		if( vhdi_test_malloc_attempts_before_fail != -1 )
		{
			vhdi_test_malloc_attempts_before_fail = -1;

			if( mount_handle != NULL )
			{
				mount_handle_free(
				 &mount_handle,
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
			 "mount_handle",
			 mount_handle );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		vhdi_test_memset_attempts_before_fail = test_number;

		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		if( vhdi_test_memset_attempts_before_fail != -1 )
		{
			vhdi_test_memset_attempts_before_fail = -1;

			if( mount_handle != NULL )
			{
				mount_handle_free(
				 &mount_handle,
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
			 "mount_handle",
			 mount_handle );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_VHDI_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_backtrace_fprint(
		 error,
		 stdout );

		libcerror_error_free(
		 &error );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests mount_handle setters, open (with parent), signal_abort, get_file_entry_by_path, close
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_tools_mount_handle_operations(
     const system_character_t *source )
{
#if defined( WINAPI ) || defined( __MINGW32__ )
	const system_character_t *child_file       = _SYSTEM_STRING( ".\\vhdi_test_mount_child.vhd" );
	const system_character_t *file_entry_path1 = _SYSTEM_STRING( "\\vhdi1" );
	const system_character_t *file_entry_path2 = _SYSTEM_STRING( "\\vhdi2" );
	const system_character_t *nonexistent_path = _SYSTEM_STRING( "\\nonexistent\\" );
	const system_character_t *path_prefix      = _SYSTEM_STRING( "\\vhdi" );
	const system_character_t *root_path        = _SYSTEM_STRING( "\\" );
	const system_character_t *test_basename    = _SYSTEM_STRING( ".\\" );
#else
	const system_character_t *child_file       = _SYSTEM_STRING( "./vhdi_test_mount_child.vhd" );
	const system_character_t *file_entry_path1 = _SYSTEM_STRING( "/vhdi1" );
	const system_character_t *file_entry_path2 = _SYSTEM_STRING( "/vhdi2" );
	const system_character_t *nonexistent_path = _SYSTEM_STRING( "/nonexistent/" );
	const system_character_t *path_prefix      = _SYSTEM_STRING( "/vhdi" );
	const system_character_t *root_path        = _SYSTEM_STRING( "/" );
	const system_character_t *test_basename    = _SYSTEM_STRING( "./" );
#endif
	libcerror_error_t *error                   = NULL;
	mount_file_entry_t *file_entry             = NULL;
	mount_handle_t *mount_handle               = NULL;
	int result                                 = 0;

	/* Initialize test
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test set_basename error cases
	 */
	result = mount_handle_set_basename(
	          NULL,
	          test_basename,
	          2,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_basename(
	          mount_handle,
	          NULL,
	          2,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_basename(
	          mount_handle,
	          test_basename,
	          0,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_basename(
	          mount_handle,
	          test_basename,
	          (size_t) ( MEMORY_MAXIMUM_ALLOCATION_SIZE / sizeof( system_character_t ) ) + 1,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_path_prefix
	 */
	result = mount_handle_set_path_prefix(
	          NULL,
	          path_prefix,
	          6,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_path_prefix(
	          mount_handle,
	          path_prefix,
	          6,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test open error cases
	 */
	result = mount_handle_open(
	          NULL,
	          child_file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_open(
	          mount_handle,
	          NULL,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_open_parent(
	          NULL,
	          NULL,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_open_parent(
	          mount_handle,
	          NULL,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_signal_abort(
	          NULL,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_close(
	          NULL,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Write synthetic fixed parent + differential child VHD pair and open
	 */
	result = vhdi_test_tools_mount_handle_write_vhd_pair(
	          "vhdi_test_mount_parent.vhd",
	          "vhdi_test_mount_child.vhd",
	          "C:\\dir\\vhdi_test_mount_parent.vhd" );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_open(
	          mount_handle,
	          child_file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test basename already set
	 */
	result = mount_handle_set_basename(
	          mount_handle,
	          test_basename,
	          2,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_file_entry_by_path
	 */
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          root_path,
	          &file_entry,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          file_entry_path1,
	          &file_entry,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          file_entry_path2,
	          &file_entry,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          nonexistent_path,
	          &file_entry,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Error cases for get_file_entry_by_path
	 */
	result = mount_handle_get_file_entry_by_path(
	          NULL,
	          root_path,
	          &file_entry,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          NULL,
	          &file_entry,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "" ),
	          &file_entry,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          file_entry_path1,
	          NULL,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test signal_abort and close
	 */
	result = mount_handle_signal_abort(
	          mount_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_close(
	          mount_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Also test opening with source argument if provided
	 */
	if( source != NULL )
	{
		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = mount_handle_set_path_prefix(
		          mount_handle,
		          path_prefix,
		          6,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = mount_handle_open(
		          mount_handle,
		          source,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = mount_handle_close(
		          mount_handle,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = mount_handle_free(
		          &mount_handle,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_backtrace_fprint(
		 error,
		 stdout );

		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	system_character_t *source = NULL;
	system_integer_t option    = 0;

	while( ( option = vhdi_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
	VHDI_TEST_RUN(
	 "mount_handle_initialize_free",
	 vhdi_test_tools_mount_handle_initialize_free );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	VHDI_TEST_RUN_WITH_ARGS(
	 "mount_handle_operations",
	 vhdi_test_tools_mount_handle_operations,
	 source );

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
