AUTOMAKE_OPTIONS = subdir-objects

AM_CPPFLAGS = \
	-I../include -I$(top_srcdir)/include \
	-I../common -I$(top_srcdir)/common \
	@LIBCERROR_CPPFLAGS@ \
	@LIBCTHREADS_CPPFLAGS@ \
	@LIBCDATA_CPPFLAGS@ \
	@LIBCLOCALE_CPPFLAGS@ \
	@LIBCNOTIFY_CPPFLAGS@ \
	@LIBCSPLIT_CPPFLAGS@ \
	@LIBUNA_CPPFLAGS@ \
	@LIBCFILE_CPPFLAGS@ \
	@LIBCPATH_CPPFLAGS@ \
	@LIBBFIO_CPPFLAGS@ \
	@LIBFCACHE_CPPFLAGS@ \
	@LIBFDATA_CPPFLAGS@ \
	@LIBFGUID_CPPFLAGS@ \
	@PTHREAD_CPPFLAGS@ \
	@LIBVHDI_DLL_IMPORT@

BUILT_SOURCES = package.m4

check_AUTOTESTS = \
	test_library \
	test_manpages \
	test_tools

if HAVE_PYTHON_TESTS
check_AUTOTESTS += test_python_module
endif

check_SCRIPTS = \
	pyvhdi_test_file.py \
	pyvhdi_test_support.py

check_PROGRAMS = \
	vhdi_test_block_allocation_table \
	vhdi_test_block_descriptor \
	vhdi_test_checksum \
	vhdi_test_debug \
	vhdi_test_dynamic_disk_header \
	vhdi_test_error \
	vhdi_test_file \
	vhdi_test_file_footer \
	vhdi_test_file_information \
	vhdi_test_image_header \
	vhdi_test_io_handle \
	vhdi_test_metadata_item_identifier \
	vhdi_test_metadata_table \
	vhdi_test_metadata_table_entry \
	vhdi_test_metadata_table_header \
	vhdi_test_metadata_values \
	vhdi_test_notify \
	vhdi_test_parent_locator \
	vhdi_test_parent_locator_entry \
	vhdi_test_parent_locator_header \
	vhdi_test_region_table \
	vhdi_test_region_table_entry \
	vhdi_test_region_table_header \
	vhdi_test_region_type_identifier \
	vhdi_test_sector_range_descriptor \
	vhdi_test_support \
	vhdi_test_tools_byte_size_string \
	vhdi_test_tools_getopt \
	vhdi_test_tools_info_handle \
	vhdi_test_tools_mount_file_entry \
	vhdi_test_tools_mount_file_system \
	vhdi_test_tools_mount_handle \
	vhdi_test_tools_output \
	vhdi_test_tools_signal

vhdi_test_block_allocation_table_SOURCES = \
	vhdi_test_block_allocation_table.c \
	vhdi_test_functions.c vhdi_test_functions.h \
	vhdi_test_libbfio.h \
	vhdi_test_libcerror.h \
	vhdi_test_libvhdi.h \
	vhdi_test_macros.h \
	vhdi_test_memory.c vhdi_test_memory.h \
	vhdi_test_unused.h

vhdi_test_block_allocation_table_LDADD = \
	@LIBFDATA_LIBADD@ \
	@LIBFCACHE_LIBADD@ \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libvhdi/libvhdi.la \
	@LIBCTHREADS_LIBADD@ \
	@LIBCERROR_LIBADD@ \
	@PTHREAD_LIBADD@

vhdi_test_block_descriptor_SOURCES = \
	vhdi_test_block_descriptor.c \
	vhdi_test_functions.c vhdi_test_functions.h \
	vhdi_test_libbfio.h \
	vhdi_test_libcerror.h \
	vhdi_test_libvhdi.h \
	vhdi_test_macros.h \
	vhdi_test_memory.c vhdi_test_memory.h \
	vhdi_test_unused.h

vhdi_test_block_descriptor_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libvhdi/libvhdi.la \
	@LIBCERROR_LIBADD@

vhdi_test_checksum_SOURCES = \
	vhdi_test_checksum.c \
	vhdi_test_libcerror.h \
	vhdi_test_libvhdi.h \
	vhdi_test_memory.c vhdi_test_memory.h \
	vhdi_test_unused.h

vhdi_test_checksum_LDADD = \
	../libvhdi/libvhdi.la \
	@LIBCERROR_LIBADD@

vhdi_test_debug_SOURCES = \
	vhdi_test_debug.c \
	vhdi_test_functions.c vhdi_test_functions.h \
	vhdi_test_libbfio.h \
	vhdi_test_libcerror.h \
	vhdi_test_libuna.h \
	vhdi_test_libvhdi.h \
	vhdi_test_macros.h \
	vhdi_test_memory.c vhdi_test_memory.h \
	vhdi_test_unused.h

vhdi_test_debug_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libvhdi/libvhdi.la \
	@LIBCERROR_LIBADD@

vhdi_test_dynamic_disk_header_SOURCES = \
	vhdi_test_dynamic_disk_header.c \
	vhdi_test_functions.c vhdi_test_functions.h \
	vhdi_test_libbfio.h \
	vhdi_test_libcerror.h \
	vhdi_test_libvhdi.h \
	vhdi_test_macros.h \
	vhdi_test_memory.c vhdi_test_memory.h \
	vhdi_test_unused.h

vhdi_test_dynamic_disk_header_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libvhdi/libvhdi.la \
	@LIBCERROR_LIBADD@

vhdi_test_error_SOURCES = \
	vhdi_test_error.c \
	vhdi_test_libvhdi.h \
	vhdi_test_macros.h \
	vhdi_test_unused.h

vhdi_test_error_LDADD = \
	../libvhdi/libvhdi.la

vhdi_test_file_SOURCES = \
	vhdi_test_file.c \
	vhdi_test_functions.c vhdi_test_functions.h \
	vhdi_test_getopt.c vhdi_test_getopt.h \
	vhdi_test_libbfio.h \
	vhdi_test_libcerror.h \
	vhdi_test_libclocale.h \
	vhdi_test_libcnotify.h \
	vhdi_test_libcpath.h \
	vhdi_test_libuna.h \
	vhdi_test_libvhdi.h \
	vhdi_test_macros.h \
	vhdi_test_memory.c vhdi_test_memory.h \
	vhdi_test_unused.h

vhdi_test_file_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libvhdi/libvhdi.la \
	@LIBCTHREADS_LIBADD@ \
	@LIBCERROR_LIBADD@ \
	@PTHREAD_LIBADD@

vhdi_test_file_footer_SOURCES = \
	vhdi_test_file_footer.c \
	vhdi_test_functions.c vhdi_test_functions.h \
	vhdi_test_libbfio.h \
	vhdi_test_libcerror.h \
	vhdi_test_libvhdi.h \
	vhdi_test_macros.h \
	vhdi_test_memory.c vhdi_test_memory.h \
	vhdi_test_unused.h

vhdi_test_file_footer_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libvhdi/libvhdi.la \
	@LIBCERROR_LIBADD@

vhdi_test_file_information_SOURCES = \
	vhdi_test_file_information.c \
	vhdi_test_functions.c vhdi_test_functions.h \
	vhdi_test_libbfio.h \
	vhdi_test_libcerror.h \
	vhdi_test_libvhdi.h \
	vhdi_test_macros.h \
	vhdi_test_memory.c vhdi_test_memory.h \
	vhdi_test_unused.h

vhdi_test_file_information_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libvhdi/libvhdi.la \
	@LIBCERROR_LIBADD@

vhdi_test_image_header_SOURCES = \
	vhdi_test_functions.c vhdi_test_functions.h \
	vhdi_test_image_header.c \
	vhdi_test_libbfio.h \
	vhdi_test_libcerror.h \
	vhdi_test_libvhdi.h \
	vhdi_test_macros.h \
	vhdi_test_memory.c vhdi_test_memory.h \
	vhdi_test_unused.h

vhdi_test_image_header_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libvhdi/libvhdi.la \
	@LIBCERROR_LIBADD@

vhdi_test_io_handle_SOURCES = \
	vhdi_test_io_handle.c \
	vhdi_test_libcerror.h \
	vhdi_test_libvhdi.h \
	vhdi_test_macros.h \
	vhdi_test_memory.c vhdi_test_memory.h \
	vhdi_test_unused.h

vhdi_test_io_handle_LDADD = \
	../libvhdi/libvhdi.la \
	@LIBCERROR_LIBADD@

vhdi_test_metadata_item_identifier_SOURCES = \
	vhdi_test_libcerror.h \
	vhdi_test_libvhdi.h \
	vhdi_test_macros.h \
	vhdi_test_memory.c vhdi_test_memory.h \
	vhdi_test_metadata_item_identifier.c \
	vhdi_test_unused.h

vhdi_test_metadata_item_identifier_LDADD = \
	../libvhdi/libvhdi.la \
	@LIBCERROR_LIBADD@

vhdi_test_metadata_table_SOURCES = \
	vhdi_test_functions.c vhdi_test_functions.h \
	vhdi_test_libbfio.h \
	vhdi_test_libcerror.h \
	vhdi_test_libvhdi.h \
	vhdi_test_macros.h \
	vhdi_test_memory.c vhdi_test_memory.h \
	vhdi_test_metadata_table.c \
	vhdi_test_unused.h

vhdi_test_metadata_table_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libvhdi/libvhdi.la \
	@LIBCERROR_LIBADD@

vhdi_test_metadata_table_entry_SOURCES = \
	vhdi_test_libcerror.h \
	vhdi_test_libvhdi.h \
	vhdi_test_macros.h \
	vhdi_test_memory.c vhdi_test_memory.h \
	vhdi_test_metadata_table_entry.c \
	vhdi_test_unused.h

vhdi_test_metadata_table_entry_LDADD = \
	../libvhdi/libvhdi.la \
	@LIBCERROR_LIBADD@

vhdi_test_metadata_table_header_SOURCES = \
	vhdi_test_libcerror.h \
	vhdi_test_libvhdi.h \
	vhdi_test_macros.h \
	vhdi_test_memory.c vhdi_test_memory.h \
	vhdi_test_metadata_table_header.c \
	vhdi_test_unused.h

vhdi_test_metadata_table_header_LDADD = \
	../libvhdi/libvhdi.la \
	@LIBCERROR_LIBADD@

vhdi_test_metadata_values_SOURCES = \
	vhdi_test_functions.c vhdi_test_functions.h \
	vhdi_test_libbfio.h \
	vhdi_test_libcerror.h \
	vhdi_test_libvhdi.h \
	vhdi_test_macros.h \
	vhdi_test_memory.c vhdi_test_memory.h \
	vhdi_test_metadata_values.c \
	vhdi_test_unused.h

vhdi_test_metadata_values_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libvhdi/libvhdi.la \
	@LIBCERROR_LIBADD@

vhdi_test_notify_SOURCES = \
	vhdi_test_function_hooks.c vhdi_test_function_hooks.h \
	vhdi_test_libbfio.h \
	vhdi_test_libcerror.h \
	vhdi_test_libvhdi.h \
	vhdi_test_macros.h \
	vhdi_test_notify.c \
	vhdi_test_unused.h

vhdi_test_notify_LDADD = \
	../libvhdi/libvhdi.la \
	@LIBCERROR_LIBADD@

vhdi_test_parent_locator_SOURCES = \
	vhdi_test_libcerror.h \
	vhdi_test_libvhdi.h \
	vhdi_test_macros.h \
	vhdi_test_memory.c vhdi_test_memory.h \
	vhdi_test_parent_locator.c \
	vhdi_test_unused.h

vhdi_test_parent_locator_LDADD = \
	../libvhdi/libvhdi.la \
	@LIBCERROR_LIBADD@

vhdi_test_parent_locator_entry_SOURCES = \
	vhdi_test_libcerror.h \
	vhdi_test_libuna.h \
	vhdi_test_libvhdi.h \
	vhdi_test_macros.h \
	vhdi_test_memory.c vhdi_test_memory.h \
	vhdi_test_parent_locator_entry.c \
	vhdi_test_unused.h

vhdi_test_parent_locator_entry_LDADD = \
	../libvhdi/libvhdi.la \
	@LIBCERROR_LIBADD@

vhdi_test_parent_locator_header_SOURCES = \
	vhdi_test_libcerror.h \
	vhdi_test_libvhdi.h \
	vhdi_test_macros.h \
	vhdi_test_memory.c vhdi_test_memory.h \
	vhdi_test_parent_locator_header.c \
	vhdi_test_unused.h

vhdi_test_parent_locator_header_LDADD = \
	../libvhdi/libvhdi.la \
	@LIBCERROR_LIBADD@

vhdi_test_region_table_SOURCES = \
	vhdi_test_functions.c vhdi_test_functions.h \
	vhdi_test_libbfio.h \
	vhdi_test_libcerror.h \
	vhdi_test_libvhdi.h \
	vhdi_test_macros.h \
	vhdi_test_memory.c vhdi_test_memory.h \
	vhdi_test_region_table.c \
	vhdi_test_unused.h

vhdi_test_region_table_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libvhdi/libvhdi.la \
	@LIBCERROR_LIBADD@

vhdi_test_region_table_entry_SOURCES = \
	vhdi_test_libcerror.h \
	vhdi_test_libvhdi.h \
	vhdi_test_macros.h \
	vhdi_test_memory.c vhdi_test_memory.h \
	vhdi_test_region_table_entry.c \
	vhdi_test_unused.h

vhdi_test_region_table_entry_LDADD = \
	../libvhdi/libvhdi.la \
	@LIBCERROR_LIBADD@

vhdi_test_region_table_header_SOURCES = \
	vhdi_test_libcerror.h \
	vhdi_test_libvhdi.h \
	vhdi_test_macros.h \
	vhdi_test_memory.c vhdi_test_memory.h \
	vhdi_test_region_table_header.c \
	vhdi_test_unused.h

vhdi_test_region_table_header_LDADD = \
	../libvhdi/libvhdi.la \
	@LIBCERROR_LIBADD@

vhdi_test_region_type_identifier_SOURCES = \
	vhdi_test_libcerror.h \
	vhdi_test_libvhdi.h \
	vhdi_test_macros.h \
	vhdi_test_memory.c vhdi_test_memory.h \
	vhdi_test_region_type_identifier.c \
	vhdi_test_unused.h

vhdi_test_region_type_identifier_LDADD = \
	../libvhdi/libvhdi.la \
	@LIBCERROR_LIBADD@

vhdi_test_sector_range_descriptor_SOURCES = \
	vhdi_test_libcerror.h \
	vhdi_test_libvhdi.h \
	vhdi_test_macros.h \
	vhdi_test_memory.c vhdi_test_memory.h \
	vhdi_test_sector_range_descriptor.c \
	vhdi_test_unused.h

vhdi_test_sector_range_descriptor_LDADD = \
	../libvhdi/libvhdi.la \
	@LIBCERROR_LIBADD@

vhdi_test_support_SOURCES = \
	vhdi_test_functions.c vhdi_test_functions.h \
	vhdi_test_getopt.c vhdi_test_getopt.h \
	vhdi_test_libbfio.h \
	vhdi_test_libcerror.h \
	vhdi_test_libclocale.h \
	vhdi_test_libcnotify.h \
	vhdi_test_libuna.h \
	vhdi_test_libvhdi.h \
	vhdi_test_macros.h \
	vhdi_test_memory.c vhdi_test_memory.h \
	vhdi_test_support.c \
	vhdi_test_unused.h

vhdi_test_support_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libvhdi/libvhdi.la \
	@LIBCERROR_LIBADD@

vhdi_test_tools_byte_size_string_SOURCES = \
	../vhditools/byte_size_string.c ../vhditools/byte_size_string.h \
	vhdi_test_libcerror.h \
	vhdi_test_macros.h \
	vhdi_test_tools_byte_size_string.c \
	vhdi_test_unused.h

vhdi_test_tools_byte_size_string_LDADD = \
	@LIBCLOCALE_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCERROR_LIBADD@

vhdi_test_tools_getopt_SOURCES = \
	../vhditools/vhditools_getopt.c ../vhditools/vhditools_getopt.h \
	vhdi_test_macros.h \
	vhdi_test_tools_getopt.c \
	vhdi_test_unused.h

vhdi_test_tools_getopt_LDADD = \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCERROR_LIBADD@

vhdi_test_tools_info_handle_SOURCES = \
	../vhditools/byte_size_string.c ../vhditools/byte_size_string.h \
	../vhditools/info_handle.c ../vhditools/info_handle.h \
	vhdi_test_getopt.c vhdi_test_getopt.h \
	vhdi_test_libcerror.h \
	vhdi_test_libvhdi.h \
	vhdi_test_macros.h \
	vhdi_test_memory.c vhdi_test_memory.h \
	vhdi_test_tools_info_handle.c \
	vhdi_test_unused.h

vhdi_test_tools_info_handle_LDADD = \
	@LIBFGUID_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	../libvhdi/libvhdi.la \
	@LIBCERROR_LIBADD@

vhdi_test_tools_mount_file_entry_SOURCES = \
	../vhditools/mount_file_entry.c ../vhditools/mount_file_entry.h \
	../vhditools/mount_file_system.c ../vhditools/mount_file_system.h \
	vhdi_test_getopt.c vhdi_test_getopt.h \
	vhdi_test_libcerror.h \
	vhdi_test_libvhdi.h \
	vhdi_test_macros.h \
	vhdi_test_memory.c vhdi_test_memory.h \
	vhdi_test_tools_mount_file_entry.c \
	vhdi_test_unused.h

vhdi_test_tools_mount_file_entry_LDADD = \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libvhdi/libvhdi.la \
	@LIBCERROR_LIBADD@

vhdi_test_tools_mount_file_system_SOURCES = \
	../vhditools/mount_file_system.c ../vhditools/mount_file_system.h \
	vhdi_test_libcerror.h \
	vhdi_test_libvhdi.h \
	vhdi_test_macros.h \
	vhdi_test_memory.c vhdi_test_memory.h \
	vhdi_test_tools_mount_file_system.c \
	vhdi_test_unused.h

vhdi_test_tools_mount_file_system_LDADD = \
	@LIBCDATA_LIBADD@ \
	../libvhdi/libvhdi.la \
	@LIBCERROR_LIBADD@

vhdi_test_tools_mount_handle_SOURCES = \
	../vhditools/mount_file_entry.c ../vhditools/mount_file_entry.h \
	../vhditools/mount_file_system.c ../vhditools/mount_file_system.h \
	../vhditools/mount_handle.c ../vhditools/mount_handle.h \
	vhdi_test_getopt.c vhdi_test_getopt.h \
	vhdi_test_libcerror.h \
	vhdi_test_libvhdi.h \
	vhdi_test_macros.h \
	vhdi_test_memory.c vhdi_test_memory.h \
	vhdi_test_tools_mount_handle.c \
	vhdi_test_unused.h

vhdi_test_tools_mount_handle_LDADD = \
	@LIBCPATH_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libvhdi/libvhdi.la \
	@LIBCERROR_LIBADD@

vhdi_test_tools_output_SOURCES = \
	../vhditools/vhditools_output.c ../vhditools/vhditools_output.h \
	vhdi_test_libcerror.h \
	vhdi_test_macros.h \
	vhdi_test_tools_output.c \
	vhdi_test_unused.h

vhdi_test_tools_output_LDADD = \
	../libvhdi/libvhdi.la \
	@LIBCERROR_LIBADD@ \
	@LIBINTL@

vhdi_test_tools_signal_SOURCES = \
	../vhditools/vhditools_signal.c ../vhditools/vhditools_signal.h \
	vhdi_test_function_hooks.c vhdi_test_function_hooks.h \
	vhdi_test_libcerror.h \
	vhdi_test_macros.h \
	vhdi_test_tools_signal.c \
	vhdi_test_unused.h

vhdi_test_tools_signal_LDADD = \
	../libvhdi/libvhdi.la \
	@LIBCERROR_LIBADD@

AUTOM4TE = autom4te
AUTOTEST = $(AUTOM4TE) --language=autotest

SUFFIXES = .at

.at:
	$(AM_V_GEN)rm -f $@ $@.tmp; \
	$(AUTOTEST) -I '$(srcdir)' -o $@.tmp $< && \
	mv $@.tmp $@

atconfig: $(top_builddir)/config.status
	cd $(top_builddir) && $(SHELL) ./config.status tests/$@

check-build: $(check_PROGRAMS)

check-local: $(check_AUTOTESTS)
	@fail=0; \
	for test_suite in $(check_AUTOTESTS); do \
		$(AM_TESTS_ENVIRONMENT) $(SHELL) "./$$test_suite" $(TESTSUITEFLAGS) || fail=1; \
		echo ""; \
	done; \
	exit $$fail

clean-local:
	for test_suite in $(check_AUTOTESTS); do \
		test ! -f "$$test_suite" || $(SHELL) "./$$test_suite" --clean; \
	done

package.m4: $(top_srcdir)/configure.ac
	$(AM_V_GEN):; \
	{ \
	  echo 'm4_define([AT_PACKAGE_NAME], [$(PACKAGE_NAME)])' ; \
	  echo 'm4_define([AT_PACKAGE_TARNAME], [$(PACKAGE_TARNAME)])' ; \
	  echo 'm4_define([AT_PACKAGE_VERSION], [$(PACKAGE_VERSION)])' ; \
	  echo 'm4_define([AT_PACKAGE_STRING], [$(PACKAGE_STRING)])' ; \
	  echo 'm4_define([AT_PACKAGE_BUGREPORT], [$(PACKAGE_BUGREPORT)])' ; \
	} > $@

test_inputs_libvhdi.at: generate_test_inputs.sh
	$(SHELL) $(srcdir)/generate_test_inputs.sh $(PACKAGE_NAME) libvhdi

test_inputs_pyvhdi.at: generate_test_inputs.sh
	$(SHELL) $(srcdir)/generate_test_inputs.sh $(PACKAGE_NAME) pyvhdi

test_inputs_vhdiinfo.at: generate_test_inputs.sh
	$(SHELL) $(srcdir)/generate_test_inputs.sh $(PACKAGE_NAME) vhdiinfo

test_library: \
	package.m4 \
	test_inputs_libvhdi.at \
	test_library.at \
	test_macros.at

test_manpages: \
	package.m4 \
	test_manpages.at

test_python_module: \
	package.m4 \
	test_inputs_pyvhdi.at \
	test_macros.at \
	test_python_module.at

test_tools: \
	package.m4 \
	test_inputs_vhdiinfo.at \
	test_macros.at \
	test_tools.at

EXTRA_DIST = \
	$(check_SCRIPTS) \
	generate_test_inputs.sh \
	package.m4 \
	test_library.at \
	test_macros.at \
	test_manpages.at \
	test_python_module.at \
	test_tools.at

CLEANFILES = \
	$(check_AUTOTESTS) \
	*.exe \
	*.tmp \
	*.vhd \
	notify_stream.log \
	test_inputs_*.at \
	vhdi_test_tools_*.log

DISTCLEANFILES = \
	*.log \
	atconfig \
	Makefile \
	Makefile.in

