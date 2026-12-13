/*
 * Library debug functions test program
 *
 * Copyright (C) 2026, Joachim Metz <joachim.metz@gmail.com>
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vhdi_test_functions.h"
#include "vhdi_test_libbfio.h"
#include "vhdi_test_libcerror.h"
#include "vhdi_test_libuna.h"
#include "vhdi_test_libvhdi.h"
#include "vhdi_test_macros.h"
#include "vhdi_test_unused.h"

#include "../libvhdi/libvhdi_debug.h"
#include "../libvhdi/libvhdi_definitions.h"
#include "../libvhdi/libvhdi_libfguid.h"

#if defined( HAVE_DEBUG_OUTPUT ) && defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )

/* Tests the libvhdi_debug_print_feature_flags function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_debug_print_feature_flags(
     void )
{
	/* Test invocation of function only
	 */
	libvhdi_debug_print_feature_flags(
	 0x00000000UL );

	libvhdi_debug_print_feature_flags(
	 0x00000001UL );

	return( 1 );
}

/* Tests the libvhdi_debug_print_disk_type function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_debug_print_disk_type(
     void )
{
	const char *string = NULL;

	/* Test regular cases
	 */
	string = libvhdi_debug_print_disk_type(
	          LIBVHDI_DISK_TYPE_FIXED );

	VHDI_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "Fixed" );

	string = libvhdi_debug_print_disk_type(
	          LIBVHDI_DISK_TYPE_DYNAMIC );

	VHDI_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "Dynamic" );

	string = libvhdi_debug_print_disk_type(
	          LIBVHDI_DISK_TYPE_DIFFERENTIAL );

	VHDI_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "Differential" );

	string = libvhdi_debug_print_disk_type(
	          0xffff );

	VHDI_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "_UNKNOWN_" );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libvhdi_debug_print_block_state function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_debug_print_block_state(
     void )
{
	const char *string = NULL;

	/* Test regular cases
	 */
	string = libvhdi_debug_print_block_state(
	          0 );

	VHDI_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "PAYLOAD_BLOCK_NOT_PRESENT / SB_BLOCK_NOT_PRESENT" );

	string = libvhdi_debug_print_block_state(
	          1 );

	VHDI_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "PAYLOAD_BLOCK_UNDEFINED" );

	string = libvhdi_debug_print_block_state(
	          2 );

	VHDI_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "PAYLOAD_BLOCK_ZERO" );

	string = libvhdi_debug_print_block_state(
	          3 );

	VHDI_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "PAYLOAD_BLOCK_UNMAPPED" );

	string = libvhdi_debug_print_block_state(
	          6 );

	VHDI_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "PAYLOAD_BLOCK_FULLY_PRESENT / SB_BLOCK_PRESENT" );

	string = libvhdi_debug_print_block_state(
	          7 );

	VHDI_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "PAYLOAD_BLOCK_PARTIALLY_PRESENT" );

	string = libvhdi_debug_print_block_state(
	          0xff );

	VHDI_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "_UNKNOWN_" );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libvhdi_debug_print_guid_value function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_debug_print_guid_value(
     void )
{
	uint8_t byte_stream[ 16 ] = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
		0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f
	};

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvhdi_debug_print_guid_value(
	          "function",
	          "value",
	          byte_stream,
	          sizeof( byte_stream ),
	          LIBFGUID_ENDIAN_LITTLE,
	          LIBFGUID_STRING_FORMAT_FLAG_USE_LOWER_CASE,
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
	result = libvhdi_debug_print_guid_value(
	          "function",
	          "value",
	          NULL,
	          sizeof( byte_stream ),
	          LIBFGUID_ENDIAN_LITTLE,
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

	result = libvhdi_debug_print_guid_value(
	          "function",
	          "value",
	          byte_stream,
	          ( sizeof( byte_stream ) - 1 ),
	          LIBFGUID_ENDIAN_LITTLE,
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

/* Tests the libvhdi_debug_print_utf16_string_value function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_debug_print_utf16_string_value(
     void )
{
	uint8_t byte_stream[ 6 ] = {
		0x41, 0x00, 0x42, 0x00, 0x43, 0x00
	};

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvhdi_debug_print_utf16_string_value(
	          "function",
	          "value",
	          byte_stream,
	          sizeof( byte_stream ),
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test cases that result in an empty value being printed
	 */
	result = libvhdi_debug_print_utf16_string_value(
	          "function",
	          "value",
	          NULL,
	          sizeof( byte_stream ),
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvhdi_debug_print_utf16_string_value(
	          "function",
	          "value",
	          byte_stream,
	          0,
	          LIBUNA_ENDIAN_LITTLE,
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
	result = libvhdi_debug_print_utf16_string_value(
	          "function",
	          "value",
	          byte_stream,
	          ( sizeof( byte_stream ) - 1 ),
	          LIBUNA_ENDIAN_LITTLE,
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

/* Tests the libvhdi_debug_print_read_offsets function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_debug_print_read_offsets(
     void )
{
	uint8_t data[ 512 ] = {
		0x00
	};
	uint8_t buffer[ 512 ] = {
		0x00
	};

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	ssize_t read_count               = 0;
	int result                       = 0;

	/* Test error cases
	 */
	result = libvhdi_debug_print_read_offsets(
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

	/* Test regular cases
	 */
	result = vhdi_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          sizeof( data ),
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

	result = libbfio_handle_set_track_offsets_read(
	          file_io_handle,
	          1,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libbfio_handle_read_buffer_at_offset(
	              file_io_handle,
	              buffer,
	              sizeof( buffer ),
	              (off64_t) 0,
	              &error );

	VHDI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) sizeof( buffer ) );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvhdi_debug_print_read_offsets(
	          file_io_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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
	 "file_io_handle",
	 file_io_handle );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_DEBUG_OUTPUT ) && defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT ) */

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

#if defined( HAVE_DEBUG_OUTPUT ) && defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )

	VHDI_TEST_RUN(
	 "libvhdi_debug_print_feature_flags",
	 vhdi_test_debug_print_feature_flags );

	VHDI_TEST_RUN(
	 "libvhdi_debug_print_disk_type",
	 vhdi_test_debug_print_disk_type );

	VHDI_TEST_RUN(
	 "libvhdi_debug_print_block_state",
	 vhdi_test_debug_print_block_state );

	VHDI_TEST_RUN(
	 "libvhdi_debug_print_guid_value",
	 vhdi_test_debug_print_guid_value );

	VHDI_TEST_RUN(
	 "libvhdi_debug_print_utf16_string_value",
	 vhdi_test_debug_print_utf16_string_value );

	VHDI_TEST_RUN(
	 "libvhdi_debug_print_read_offsets",
	 vhdi_test_debug_print_read_offsets );

#endif /* defined( HAVE_DEBUG_OUTPUT ) && defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( HAVE_DEBUG_OUTPUT ) && defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( HAVE_DEBUG_OUTPUT ) && defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT ) */
}