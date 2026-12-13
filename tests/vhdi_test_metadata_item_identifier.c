/*
 * Library metadata_item_identifier type test program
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

#include "vhdi_test_libcerror.h"
#include "vhdi_test_libvhdi.h"
#include "vhdi_test_macros.h"
#include "vhdi_test_unused.h"

#include "../libvhdi/libvhdi_metadata_item_identifier.h"

#if defined( HAVE_DEBUG_OUTPUT ) && defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )

/* Tests the libvhdi_metadata_item_identifier_get_description function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_metadata_item_identifier_get_description(
     void )
{
	uint8_t guid_data[ 16 ] = {
		0x00
	};

	const char *description = NULL;

	/* Test regular cases
	 */
	description = libvhdi_metadata_item_identifier_get_description(
	               libvhdi_metadata_item_identifier_file_parameters );

	VHDI_TEST_ASSERT_EQUAL_STRING(
	 "description",
	 description,
	 "File parameters" );

	description = libvhdi_metadata_item_identifier_get_description(
	               libvhdi_metadata_item_identifier_logical_sector_size );

	VHDI_TEST_ASSERT_EQUAL_STRING(
	 "description",
	 description,
	 "Logical sector size" );

	description = libvhdi_metadata_item_identifier_get_description(
	               libvhdi_metadata_item_identifier_parent_locator );

	VHDI_TEST_ASSERT_EQUAL_STRING(
	 "description",
	 description,
	 "Parent locator" );

	description = libvhdi_metadata_item_identifier_get_description(
	               libvhdi_metadata_item_identifier_physical_sector_size );

	VHDI_TEST_ASSERT_EQUAL_STRING(
	 "description",
	 description,
	 "Physical sector size" );

	description = libvhdi_metadata_item_identifier_get_description(
	               libvhdi_metadata_item_identifier_virtual_disk_identifier );

	VHDI_TEST_ASSERT_EQUAL_STRING(
	 "description",
	 description,
	 "Virtual disk identifier" );

	description = libvhdi_metadata_item_identifier_get_description(
	               libvhdi_metadata_item_identifier_virtual_disk_size );

	VHDI_TEST_ASSERT_EQUAL_STRING(
	 "description",
	 description,
	 "Virtual disk size" );

	/* Test error cases
	 */
	description = libvhdi_metadata_item_identifier_get_description(
	               NULL );

	VHDI_TEST_ASSERT_EQUAL_STRING(
	 "description",
	 description,
	 "Invalid metadata item identifier" );

	description = libvhdi_metadata_item_identifier_get_description(
	               guid_data );

	VHDI_TEST_ASSERT_EQUAL_STRING(
	 "description",
	 description,
	 "Unknown" );

	return( 1 );

on_error:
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
	 "libvhdi_metadata_item_identifier_get_description",
	 vhdi_test_metadata_item_identifier_get_description );

#endif /* defined( HAVE_DEBUG_OUTPUT ) && defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( HAVE_DEBUG_OUTPUT ) && defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( HAVE_DEBUG_OUTPUT ) && defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT ) */
}