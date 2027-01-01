/*
 * Tools info_handle type test program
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

#include "../vhditools/info_handle.h"

/* Calculates a VHD ones-complement checksum over data
 */
static uint32_t vhdi_test_tools_info_handle_calculate_vhd_checksum(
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

/* Generates a minimal differential VHD image on disk for testing parent fields
 * Returns 1 if successful or -1 on error
 */
static int vhdi_test_tools_info_handle_write_diff_vhd(
            const system_character_t *filename )
{
	uint8_t child_guid[ 16 ] = {
		0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22 };
	uint8_t parent_guid[ 16 ] = {
		0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11 };

	const char *parent_name = "parent.vhd";
	FILE *file_stream       = NULL;
	uint8_t *data           = NULL;
	uint8_t *ddh            = NULL;
	uint8_t *footer         = NULL;
	size_t char_index       = 0;
	size_t total_size       = 512 + 1024 + 512 + 512;
	size_t write_count      = 0;
	uint32_t checksum       = 0;

	data = (uint8_t *) memory_allocate(
	                    total_size );

	if( data == NULL )
	{
		return( -1 );
	}
	if( memory_set(
	     data,
	     0,
	     total_size ) == NULL )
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
	checksum = vhdi_test_tools_info_handle_calculate_vhd_checksum(
	            footer,
	            512 );

	byte_stream_copy_from_uint32_big_endian(
	 &( footer[ 64 ] ),
	 checksum );

	if( memory_copy(
	     &( data[ total_size - 512 ] ),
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
	     parent_name[ char_index ] != 0;
	     char_index++ )
	{
		ddh[ 64 + ( char_index * 2 ) ]     = 0;
		ddh[ 64 + ( char_index * 2 ) + 1 ] = (uint8_t) parent_name[ char_index ];
	}
	checksum = vhdi_test_tools_info_handle_calculate_vhd_checksum(
	            ddh,
	            1024 );

	byte_stream_copy_from_uint32_big_endian(
	 &( ddh[ 36 ] ),
	 checksum );

	byte_stream_copy_from_uint32_big_endian(
	 &( data[ 1536 ] ),
	 0xffffffffUL );

	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_OPEN_WRITE );

	if( file_stream == NULL )
	{
		goto on_error;
	}
	write_count = file_stream_write(
	               file_stream,
	               data,
	               total_size );

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		file_stream = NULL;

		goto on_error;
	}
	file_stream = NULL;

	memory_free(
	 data );

	if( write_count != total_size )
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

/* Tests the info_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_VHDI_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_initialize(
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

	info_handle = (info_handle_t *) 0x12345678UL;

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	info_handle = NULL;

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

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( vhdi_test_malloc_attempts_before_fail != -1 )
		{
			vhdi_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( vhdi_test_memset_attempts_before_fail != -1 )
		{
			vhdi_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_free function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_tools_info_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = info_handle_free(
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

/* Tests the info_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_tools_info_handle_signal_abort(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = info_handle_signal_abort(
	          info_handle,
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
	result = info_handle_signal_abort(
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

	result = info_handle_free(
	          &info_handle,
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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests info_handle_open_input, info_handle_close, and info_handle_image_fprint
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_tools_info_handle_open_close_fprint(
     const system_character_t *source )
{
	const system_character_t *diff_filename = _SYSTEM_STRING( "vhdi_test_tools_info_diff.vhd" );
	FILE *output_stream                     = NULL;
	info_handle_t *info_handle              = NULL;
	libcerror_error_t *error                = NULL;
	int result                              = 0;

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = info_handle_open_input(
	          NULL,
	          diff_filename,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_open_input(
	          info_handle,
	          NULL,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_close(
	          NULL,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_close(
	          info_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_image_fprint(
	          NULL,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test with synthetic differential VHD (covers parent identifier and parent filename)
	 */
	result = vhdi_test_tools_info_handle_write_diff_vhd(
	          diff_filename );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	output_stream = file_stream_open(
	                 _SYSTEM_STRING( "vhdi_test_tools_info_handle.log" ),
	                 FILE_STREAM_OPEN_WRITE );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	info_handle->notify_stream = output_stream;

	result = info_handle_open_input(
	          info_handle,
	          diff_filename,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_image_fprint(
	          info_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_close(
	          info_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test with source input file if provided
	 */
	if( source != NULL )
	{
		result = info_handle_open_input(
		          info_handle,
		          source,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = info_handle_image_fprint(
		          info_handle,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VHDI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_close(
		          info_handle,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );
	}
	/* Clean up
	 */
	result = file_stream_close(
	          output_stream );

	output_stream = NULL;

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_free(
	          &info_handle,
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
	if( output_stream != NULL )
	{
		file_stream_close(
		 output_stream );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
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
	 "info_handle_initialize",
	 vhdi_test_tools_info_handle_initialize );

	VHDI_TEST_RUN(
	 "info_handle_free",
	 vhdi_test_tools_info_handle_free );

	VHDI_TEST_RUN(
	 "info_handle_signal_abort",
	 vhdi_test_tools_info_handle_signal_abort );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	VHDI_TEST_RUN_WITH_ARGS(
	 "info_handle_open_close_fprint",
	 vhdi_test_tools_info_handle_open_close_fprint,
	 source );

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
