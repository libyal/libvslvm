/*
 * Tools mount_file_entry type test program
 *
 * Copyright (C) 2014-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_SYS_STAT_H )
#include <sys/stat.h>
#endif

#include "vslvm_test_libbfio.h"
#include "vslvm_test_libcerror.h"
#include "vslvm_test_libvslvm.h"
#include "vslvm_test_macros.h"
#include "vslvm_test_memory.h"
#include "vslvm_test_unused.h"

#include "../vslvmtools/mount_file_entry.h"
#include "../vslvmtools/mount_file_system.h"

#if !defined( LIBVSLVM_HAVE_BFIO )

LIBVSLVM_EXTERN \
int libvslvm_handle_open_file_io_handle(
     libvslvm_handle_t *handle,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libvslvm_error_t **error );

LIBVSLVM_EXTERN \
int libvslvm_handle_open_physical_volume_files_file_io_pool(
     libvslvm_handle_t *handle,
     libbfio_pool_t *file_io_pool,
     libcerror_error_t **error );

#endif /* !defined( LIBVSLVM_HAVE_BFIO ) */

/* Calculates the LVM2 weak CRC-32 checksum of a buffer
 * Returns the checksum value
 */
static uint32_t vslvm_test_tools_mount_file_entry_calculate_crc32(
                 const uint8_t *buffer,
                 size_t size )
{
	size_t buffer_offset = 0;
	uint32_t checksum    = 0xf597a6cfUL;
	uint8_t bit_iterator = 0;

	for( buffer_offset = 0;
	     buffer_offset < size;
	     buffer_offset++ )
	{
		checksum ^= buffer[ buffer_offset ];

		for( bit_iterator = 0;
		     bit_iterator < 8;
		     bit_iterator++ )
		{
			if( ( checksum & 1 ) != 0 )
			{
				checksum = 0xedb88320UL ^ ( checksum >> 1 );
			}
			else
			{
				checksum >>= 1;
			}
		}
	}
	return( checksum );
}

/* Generates a synthetic 73728-byte LVM2 image buffer with 1 PV and 1 LV
 * Returns a newly allocated buffer or NULL on error
 */
static uint8_t *vslvm_test_tools_mount_file_entry_generate_lvm_image(
                 size_t *image_data_size )
{
	const char *metadata_text =
		"vg0 {\n"
		"id = \"123456-1234-1234-1234-1234-1234-123456\"\n"
		"seqno = 1\n"
		"format = \"lvm2\"\n"
		"status = [\"RESIZEABLE\", \"READ\", \"WRITE\"]\n"
		"flags = []\n"
		"extent_size = 128\n"
		"max_lv = 0\n"
		"max_pv = 0\n"
		"physical_volumes {\n"
		"pv0 {\n"
		"id = \"abcdef-1234-5678-9012-3456-7890-123456\"\n"
		"device = \"/dev/loop0\"\n"
		"status = [\"ALLOCATABLE\"]\n"
		"flags = []\n"
		"dev_size = 144\n"
		"pe_start = 16\n"
		"pe_count = 1\n"
		"}\n"
		"}\n"
		"logical_volumes {\n"
		"lv0 {\n"
		"id = \"fedcba-4321-8765-2109-6543-0987-654321\"\n"
		"status = [\"READ\", \"WRITE\", \"VISIBLE\"]\n"
		"flags = []\n"
		"segment_count = 1\n"
		"segment1 {\n"
		"start_extent = 0\n"
		"extent_count = 1\n"
		"type = \"striped\"\n"
		"stripe_count = 1\n"
		"stripes = [\n"
		"\"pv0\", 0\n"
		"]\n"
		"}\n"
		"}\n"
		"}\n"
		"}\n";

	uint8_t *image_data        = NULL;
	size_t data_size           = 73728;
	size_t metadata_size       = 0;
	uint32_t mda_checksum      = 0;
	uint32_t metadata_checksum = 0;
	uint32_t pv_checksum       = 0;

	image_data = (uint8_t *) memory_allocate(
	                          data_size );

	if( image_data == NULL )
	{
		return( NULL );
	}
	if( memory_set(
	     image_data,
	     0,
	     data_size ) == NULL )
	{
		memory_free(
		 image_data );

		return( NULL );
	}
	if( memory_copy(
	     &( image_data[ 512 ] ),
	     "LABELONE",
	     8 ) == NULL )
	{
		memory_free(
		 image_data );

		return( NULL );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 520 ] ),
	 (uint64_t) 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 532 ] ),
	 (uint32_t) 32 );

	if( memory_copy(
	     &( image_data[ 536 ] ),
	     "LVM2 001",
	     8 ) == NULL )
	{
		memory_free(
		 image_data );

		return( NULL );
	}
	if( memory_copy(
	     &( image_data[ 544 ] ),
	     "abcdef12345678901234567890123456",
	     32 ) == NULL )
	{
		memory_free(
		 image_data );

		return( NULL );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 576 ] ),
	 (uint64_t) data_size );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 584 ] ),
	 (uint64_t) 8192 );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 616 ] ),
	 (uint64_t) 4096 );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 624 ] ),
	 (uint64_t) 4096 );

	pv_checksum = vslvm_test_tools_mount_file_entry_calculate_crc32(
	               &( image_data[ 532 ] ),
	               512 - 20 );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 528 ] ),
	 pv_checksum );

	metadata_size = narrow_string_length(
	                 metadata_text );

	if( memory_copy(
	     &( image_data[ 4608 ] ),
	     metadata_text,
	     metadata_size ) == NULL )
	{
		memory_free(
		 image_data );

		return( NULL );
	}
	metadata_checksum = vslvm_test_tools_mount_file_entry_calculate_crc32(
	                     &( image_data[ 4608 ] ),
	                     metadata_size );

	if( memory_copy(
	     &( image_data[ 4100 ] ),
	     "\x20LVM2\x20x[5A%r0N*>",
	     16 ) == NULL )
	{
		memory_free(
		 image_data );

		return( NULL );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 4116 ] ),
	 (uint32_t) 1 );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 4120 ] ),
	 (uint64_t) 4096 );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 4128 ] ),
	 (uint64_t) 4096 );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 4136 ] ),
	 (uint64_t) 512 );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 4144 ] ),
	 (uint64_t) metadata_size );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 4152 ] ),
	 metadata_checksum );

	mda_checksum = vslvm_test_tools_mount_file_entry_calculate_crc32(
	                &( image_data[ 4100 ] ),
	                508 );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 4096 ] ),
	 mda_checksum );

	if( memory_copy(
	     &( image_data[ 8192 ] ),
	     "MOUNTENTRYDATA!!",
	     16 ) == NULL )
	{
		memory_free(
		 image_data );

		return( NULL );
	}
	*image_data_size = data_size;

	return( image_data );
}

/* Tests the mount_file_entry_initialize and mount_file_entry_free functions
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_tools_mount_file_entry_initialize(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_entry_t *file_entry   = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

#if defined( HAVE_VSLVM_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 2;
	int number_of_memset_fail_tests  = 1;
	int test_number                  = 0;
#endif

	/* Initialize test
	 */
	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases (NULL name and non-NULL name)
	 */
	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          -1,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          0,
	          _SYSTEM_STRING( "lvm1" ),
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = mount_file_entry_initialize(
	          NULL,
	          file_system,
	          0,
	          _SYSTEM_STRING( "lvm1" ),
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	file_entry = (mount_file_entry_t *) 0x12345678UL;

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          0,
	          _SYSTEM_STRING( "lvm1" ),
	          &error );

	file_entry = NULL;

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_initialize(
	          &file_entry,
	          NULL,
	          0,
	          _SYSTEM_STRING( "lvm1" ),
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_free(
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_VSLVM_TEST_MEMORY )
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		vslvm_test_malloc_attempts_before_fail = test_number;

		result = mount_file_entry_initialize(
		          &file_entry,
		          file_system,
		          0,
		          _SYSTEM_STRING( "lvm1" ),
		          &error );

		if( vslvm_test_malloc_attempts_before_fail != -1 )
		{
			vslvm_test_malloc_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				mount_file_entry_free(
				 &file_entry,
				 NULL );
			}
		}
		else
		{
			VSLVM_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			VSLVM_TEST_ASSERT_IS_NULL(
			 "file_entry",
			 file_entry );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		vslvm_test_memset_attempts_before_fail = test_number;

		result = mount_file_entry_initialize(
		          &file_entry,
		          file_system,
		          0,
		          _SYSTEM_STRING( "lvm1" ),
		          &error );

		if( vslvm_test_memset_attempts_before_fail != -1 )
		{
			vslvm_test_memset_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				mount_file_entry_free(
				 &file_entry,
				 NULL );
			}
		}
		else
		{
			VSLVM_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			libcerror_error_free(
			 &error );
		}
	}
#if defined( OPTIMIZATION_DISABLED )
	vslvm_test_memcpy_attempts_before_fail = 0;

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          0,
	          _SYSTEM_STRING( "lvm1" ),
	          &error );

	if( vslvm_test_memcpy_attempts_before_fail != -1 )
	{
		vslvm_test_memcpy_attempts_before_fail = -1;

		if( file_entry != NULL )
		{
			mount_file_entry_free(
			 &file_entry,
			 NULL );
		}
	}
	else
	{
		VSLVM_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_VSLVM_TEST_MEMORY ) */

	result = mount_file_system_free(
	          &file_system,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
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
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_entry getters, sub-entries, read, and size functions
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_tools_mount_file_entry_operations(
     void )
{
	uint8_t read_buffer[ 16 ];
	system_character_t name_buffer[ 32 ];

	libbfio_handle_t *file_io_handle          = NULL;
	libbfio_handle_t *pv_file_io_handle       = NULL;
	libbfio_pool_t *file_io_pool              = NULL;
	libcerror_error_t *error                  = NULL;
	libvslvm_handle_t *handle                 = NULL;
	libvslvm_logical_volume_t *logical_volume = NULL;
	libvslvm_volume_group_t *volume_group     = NULL;
	mount_file_entry_t *lv_entry              = NULL;
	mount_file_entry_t *parent_entry          = NULL;
	mount_file_entry_t *root_entry            = NULL;
	mount_file_entry_t *sub_entry             = NULL;
	mount_file_system_t *file_system          = NULL;
	uint8_t *image_data                       = NULL;
	size64_t size                             = 0;
	size_t image_data_size                    = 0;
	size_t name_size                          = 0;
	ssize_t read_count                        = 0;
	uint64_t timestamp                        = 0;
	uint16_t file_mode                        = 0;
	int compare_result                        = 0;
	int entry_index                           = 0;
	int number_of_sub_entries                 = 0;
	int result                                = 0;

	/* Set up in-memory LVM2 handle and logical volume
	 */
	image_data = vslvm_test_tools_mount_file_entry_generate_lvm_image(
	              &image_data_size );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "image_data",
	 image_data );

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          image_data,
	          image_data_size,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_handle_initialize(
	          &handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBVSLVM_OPEN_READ,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_initialize(
	          &file_io_pool,
	          0,
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_initialize(
	          &pv_file_io_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          pv_file_io_handle,
	          image_data,
	          image_data_size,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_append_handle(
	          file_io_pool,
	          &entry_index,
	          pv_file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	pv_file_io_handle = NULL;

	result = libvslvm_handle_open_physical_volume_files_file_io_pool(
	          handle,
	          file_io_pool,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_handle_get_volume_group(
	          handle,
	          &volume_group,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_volume_group_get_logical_volume(
	          volume_group,
	          0,
	          &logical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/lvm" ),
	          5,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_append_logical_volume(
	          file_system,
	          logical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_initialize(
	          &root_entry,
	          file_system,
	          -1,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_initialize(
	          &lv_entry,
	          file_system,
	          0,
	          _SYSTEM_STRING( "lvm1" ),
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_parent_file_entry
	 */
	result = mount_file_entry_get_parent_file_entry(
	          root_entry,
	          &parent_entry,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_file_entry_get_parent_file_entry(
	          lv_entry,
	          &parent_entry,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "parent_entry",
	 parent_entry );

	/* Error cases for get_parent_file_entry
	 */
	result = mount_file_entry_get_parent_file_entry(
	          lv_entry,
	          &parent_entry,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_free(
	          &parent_entry,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_parent_file_entry(
	          NULL,
	          &parent_entry,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_parent_file_entry(
	          lv_entry,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test timestamp getters (regular and error cases)
	 */
	result = mount_file_entry_get_creation_time(
	          lv_entry,
	          &timestamp,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_creation_time(
	          NULL,
	          &timestamp,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_creation_time(
	          lv_entry,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_access_time(
	          lv_entry,
	          &timestamp,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_access_time(
	          NULL,
	          &timestamp,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_access_time(
	          lv_entry,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_modification_time(
	          lv_entry,
	          &timestamp,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_modification_time(
	          NULL,
	          &timestamp,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_modification_time(
	          lv_entry,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_inode_change_time(
	          lv_entry,
	          &timestamp,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_inode_change_time(
	          NULL,
	          &timestamp,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_inode_change_time(
	          lv_entry,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_file_mode
	 */
	result = mount_file_entry_get_file_mode(
	          root_entry,
	          &file_mode,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_UINT16(
	 "file_mode",
	 file_mode,
	 (uint16_t) ( S_IFDIR | 0555 ) );

	result = mount_file_entry_get_file_mode(
	          lv_entry,
	          &file_mode,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_UINT16(
	 "file_mode",
	 file_mode,
	 (uint16_t) ( S_IFREG | 0444 ) );

	result = mount_file_entry_get_file_mode(
	          NULL,
	          &file_mode,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_file_mode(
	          lv_entry,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_name_size and get_name
	 */
	result = mount_file_entry_get_name_size(
	          lv_entry,
	          &name_size,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_SIZE(
	 "name_size",
	 name_size,
	 (size_t) 5 );

	result = mount_file_entry_get_name_size(
	          NULL,
	          &name_size,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name_size(
	          lv_entry,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name(
	          lv_entry,
	          name_buffer,
	          32,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	compare_result = system_string_compare(
	                  name_buffer,
	                  _SYSTEM_STRING( "lvm1" ),
	                  4 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	result = mount_file_entry_get_name(
	          NULL,
	          name_buffer,
	          32,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name(
	          root_entry,
	          name_buffer,
	          32,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name(
	          lv_entry,
	          NULL,
	          32,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name(
	          lv_entry,
	          name_buffer,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name(
	          lv_entry,
	          name_buffer,
	          2,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_number_of_sub_file_entries and get_sub_file_entry_by_index
	 */
	result = mount_file_entry_get_number_of_sub_file_entries(
	          root_entry,
	          &number_of_sub_entries,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_entries",
	 number_of_sub_entries,
	 1 );

	result = mount_file_entry_get_number_of_sub_file_entries(
	          lv_entry,
	          &number_of_sub_entries,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_entries",
	 number_of_sub_entries,
	 0 );

	result = mount_file_entry_get_number_of_sub_file_entries(
	          NULL,
	          &number_of_sub_entries,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_number_of_sub_file_entries(
	          root_entry,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          0,
	          &sub_entry,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "sub_entry",
	 sub_entry );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          0,
	          &sub_entry,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_free(
	          &sub_entry,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          NULL,
	          0,
	          &sub_entry,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          0,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          -1,
	          &sub_entry,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          5,
	          &sub_entry,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test read_buffer_at_offset
	 */
	read_count = mount_file_entry_read_buffer_at_offset(
	              lv_entry,
	              read_buffer,
	              16,
	              0,
	              &error );

	VSLVM_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	compare_result = memory_compare(
	                  read_buffer,
	                  "MOUNTENTRYDATA!!",
	                  16 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	read_count = mount_file_entry_read_buffer_at_offset(
	              NULL,
	              read_buffer,
	              16,
	              0,
	              &error );

	VSLVM_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = mount_file_entry_read_buffer_at_offset(
	              root_entry,
	              read_buffer,
	              16,
	              0,
	              &error );

	VSLVM_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = mount_file_entry_read_buffer_at_offset(
	              lv_entry,
	              NULL,
	              16,
	              0,
	              &error );

	VSLVM_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	/* Test get_size
	 */
	result = mount_file_entry_get_size(
	          root_entry,
	          &size,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 0 );

	result = mount_file_entry_get_size(
	          lv_entry,
	          &size,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 65536 );

	result = mount_file_entry_get_size(
	          NULL,
	          &size,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_size(
	          root_entry,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_size(
	          lv_entry,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = mount_file_entry_free(
	          &lv_entry,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_free(
	          &root_entry,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_free(
	          &file_system,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_logical_volume_free(
	          &logical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_volume_group_free(
	          &volume_group,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_handle_close(
	          handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libvslvm_handle_free(
	          &handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_free(
	          &file_io_pool,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 image_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( sub_entry != NULL )
	{
		mount_file_entry_free(
		 &sub_entry,
		 NULL );
	}
	if( parent_entry != NULL )
	{
		mount_file_entry_free(
		 &parent_entry,
		 NULL );
	}
	if( lv_entry != NULL )
	{
		mount_file_entry_free(
		 &lv_entry,
		 NULL );
	}
	if( root_entry != NULL )
	{
		mount_file_entry_free(
		 &root_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	if( logical_volume != NULL )
	{
		libvslvm_logical_volume_free(
		 &logical_volume,
		 NULL );
	}
	if( volume_group != NULL )
	{
		libvslvm_volume_group_free(
		 &volume_group,
		 NULL );
	}
	if( handle != NULL )
	{
		libvslvm_handle_free(
		 &handle,
		 NULL );
	}
	if( pv_file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &pv_file_io_handle,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( image_data != NULL )
	{
		memory_free(
		 image_data );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc VSLVM_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] VSLVM_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc VSLVM_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] VSLVM_TEST_ATTRIBUTE_UNUSED )
#endif
{
	VSLVM_TEST_UNREFERENCED_PARAMETER( argc )
	VSLVM_TEST_UNREFERENCED_PARAMETER( argv )

	VSLVM_TEST_RUN(
	 "mount_file_entry_initialize",
	 vslvm_test_tools_mount_file_entry_initialize );

	VSLVM_TEST_RUN(
	 "mount_file_entry_operations",
	 vslvm_test_tools_mount_file_entry_operations );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
