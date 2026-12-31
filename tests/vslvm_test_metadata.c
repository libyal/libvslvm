/*
 * Library metadata type test program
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
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vslvm_test_libbfio.h"
#include "vslvm_test_libcerror.h"
#include "vslvm_test_libvslvm.h"
#include "vslvm_test_macros.h"
#include "vslvm_test_memory.h"
#include "vslvm_test_unused.h"

#include "../libvslvm/libvslvm_checksum.h"
#include "../libvslvm/libvslvm_logical_volume_values.h"
#include "../libvslvm/libvslvm_metadata.h"
#include "../libvslvm/libvslvm_segment.h"
#include "../libvslvm/libvslvm_volume_group.h"

#if defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT )

/* Tests the libvslvm_metadata_initialize function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_metadata_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libvslvm_metadata_t *metadata   = NULL;
	int result                      = 0;

#if defined( HAVE_VSLVM_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libvslvm_metadata_initialize(
	          &metadata,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "metadata",
	 metadata );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvslvm_metadata_free(
	          &metadata,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "metadata",
	 metadata );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvslvm_metadata_initialize(
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	metadata = (libvslvm_metadata_t *) 0x12345678UL;

	result = libvslvm_metadata_initialize(
	          &metadata,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	metadata = NULL;

#if defined( HAVE_VSLVM_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libvslvm_metadata_initialize with malloc failing
		 */
		vslvm_test_malloc_attempts_before_fail = test_number;

		result = libvslvm_metadata_initialize(
		          &metadata,
		          &error );

		if( vslvm_test_malloc_attempts_before_fail != -1 )
		{
			vslvm_test_malloc_attempts_before_fail = -1;

			if( metadata != NULL )
			{
				libvslvm_metadata_free(
				 &metadata,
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
			 "metadata",
			 metadata );

			VSLVM_TEST_ASSERT_IS_NOT_NULL(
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
		/* Test libvslvm_metadata_initialize with memset failing
		 */
		vslvm_test_memset_attempts_before_fail = test_number;

		result = libvslvm_metadata_initialize(
		          &metadata,
		          &error );

		if( vslvm_test_memset_attempts_before_fail != -1 )
		{
			vslvm_test_memset_attempts_before_fail = -1;

			if( metadata != NULL )
			{
				libvslvm_metadata_free(
				 &metadata,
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
			 "metadata",
			 metadata );

			VSLVM_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_VSLVM_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( metadata != NULL )
	{
		libvslvm_metadata_free(
		 &metadata,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_metadata_free function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_metadata_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvslvm_metadata_free(
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libvslvm_metadata_get_volume_group function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_metadata_get_volume_group(
     void )
{
	libcerror_error_t *error              = NULL;
	libvslvm_metadata_t *metadata         = NULL;
	libvslvm_volume_group_t *volume_group = 0;
	int result                            = 0;
	int volume_group_is_set               = 0;

	/* Initialize test
	 */
	result = libvslvm_metadata_initialize(
	          &metadata,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "metadata",
	 metadata );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvslvm_metadata_get_volume_group(
	          metadata,
	          &volume_group,
	          &error );

	VSLVM_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	volume_group_is_set = result;

	if( volume_group_is_set != 0 )
	{
		VSLVM_TEST_ASSERT_IS_NOT_NULL(
		 "volume_group",
		 volume_group );

		result = libvslvm_volume_group_free(
		          &volume_group,
		          &error );

		VSLVM_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSLVM_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libvslvm_metadata_get_volume_group(
	          NULL,
	          &volume_group,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "volume_group",
	 volume_group );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( volume_group_is_set != 0 )
	{
		result = libvslvm_metadata_get_volume_group(
		          metadata,
		          NULL,
		          &error );

		VSLVM_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VSLVM_TEST_ASSERT_IS_NULL(
		 "volume_group",
		 volume_group );

		VSLVM_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Clean up
	 */
	result = libvslvm_metadata_free(
	          &metadata,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "metadata",
	 metadata );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume_group != NULL )
	{
		libvslvm_volume_group_free(
		 &volume_group,
		 NULL );
	}
	if( metadata != NULL )
	{
		libvslvm_metadata_free(
		 &metadata,
		 NULL );
	}
	return( 0 );
}

const char *vslvm_test_metadata_data =
	"test_vg {\n"
	"id = \"123456-7890-1234-5678-9012-3456-789012\"\n"
	"seqno = 3\n"
	"format = \"lvm2\"\n"
	"status = [\"RESIZEABLE\", \"READ\", \"WRITE\"]\n"
	"flags = []\n"
	"extent_size = 8192\n"
	"max_lv = 0\n"
	"max_pv = 0\n"
	"metadata_copies = 0\n"
	"\n"
	"physical_volumes {\n"
	"\n"
	"pv0 {\n"
	"id = \"abcdef-1234-5678-9012-3456-7890-123456\"\n"
	"device = \"/dev/sda1\"\n"
	"\n"
	"status = [\"ALLOCATABLE\"]\n"
	"flags = []\n"
	"dev_size = 2097152\n"
	"pe_start = 2048\n"
	"pe_count = 255\n"
	"}\n"
	"\n"
	"pv1 {\n"
	"id = \"abcdef-1234-5678-9012-3456-7890-654321\"\n"
	"device = \"/dev/sdb1\"\n"
	"status = [\"ALLOCATABLE\"]\n"
	"flags = []\n"
	"dev_size = 2097152\n"
	"pe_start = 2048\n"
	"pe_count = 255\n"
	"}\n"
	"}\n"
	"\n"
	"logical_volumes {\n"
	"\n"
	"lv0 {\n"
	"id = \"fedcba-4321-8765-2109-6543-0987-654321\"\n"
	"status = [\"READ\", \"WRITE\", \"VISIBLE\"]\n"
	"flags = []\n"
	"segment_count = 2\n"
	"\n"
	"segment1 {\n"
	"start_extent = 0\n"
	"extent_count = 16\n"
	"\n"
	"type = \"striped\"\n"
	"stripe_count = 1\n"
	"\n"
	"stripes = [\n"
	"\"pv0\", 0\n"
	"]\n"
	"}\n"
	"\n"
	"segment2 {\n"
	"start_extent = 16\n"
	"extent_count = 16\n"
	"type = \"striped\"\n"
	"stripe_count = 1\n"
	"stripes = [\n"
	"\"pv1\", 0\n"
	"]\n"
	"}\n"
	"}\n"
	"}\n"
	"}\n"
	"# Generated by LVM2\n";

/* Tests the libvslvm_metadata_read_data function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_metadata_read_data(
     void )
{
	char name[ 32 ];

	libcerror_error_t *error              = NULL;
	libvslvm_metadata_t *metadata         = NULL;
	libvslvm_volume_group_t *volume_group = NULL;
	size64_t extent_size                  = 0;
	size_t metadata_data_size             = 0;
	uint32_t checksum                     = 0;
	uint32_t sequence_number              = 0;
	int number_of_logical_volumes         = 0;
	int number_of_physical_volumes        = 0;
	int result                            = 0;

	/* Initialize test
	 */
	result = libvslvm_metadata_initialize(
	          &metadata,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "metadata",
	 metadata );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	metadata_data_size = narrow_string_length(
	                      vslvm_test_metadata_data );

	result = libvslvm_checksum_calculate_weak_crc32(
	          &checksum,
	          (const uint8_t *) vslvm_test_metadata_data,
	          metadata_data_size,
	          0xf597a6cfUL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvslvm_metadata_read_data(
	          metadata,
	          (const uint8_t *) vslvm_test_metadata_data,
	          metadata_data_size,
	          checksum,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvslvm_metadata_get_volume_group(
	          metadata,
	          &volume_group,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "volume_group",
	 volume_group );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvslvm_volume_group_get_name(
	          volume_group,
	          name,
	          32,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          name,
	          "test_vg",
	          8 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libvslvm_volume_group_get_sequence_number(
	          volume_group,
	          &sequence_number,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_UINT32(
	 "sequence_number",
	 sequence_number,
	 (uint32_t) 3 );

	result = libvslvm_volume_group_get_extent_size(
	          volume_group,
	          &extent_size,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_UINT64(
	 "extent_size",
	 extent_size,
	 (size64_t) ( 8192 * 512 ) );

	result = libvslvm_volume_group_get_number_of_physical_volumes(
	          volume_group,
	          &number_of_physical_volumes,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "number_of_physical_volumes",
	 number_of_physical_volumes,
	 2 );

	result = libvslvm_volume_group_get_number_of_logical_volumes(
	          volume_group,
	          &number_of_logical_volumes,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "number_of_logical_volumes",
	 number_of_logical_volumes,
	 1 );

	result = libvslvm_volume_group_free(
	          &volume_group,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "volume_group",
	 volume_group );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvslvm_metadata_read_data(
	          NULL,
	          (const uint8_t *) vslvm_test_metadata_data,
	          metadata_data_size,
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvslvm_metadata_read_data(
	          metadata,
	          NULL,
	          metadata_data_size,
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvslvm_metadata_read_data(
	          metadata,
	          (const uint8_t *) vslvm_test_metadata_data,
	          0,
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvslvm_metadata_read_data(
	          metadata,
	          (const uint8_t *) vslvm_test_metadata_data,
	          (size_t) SSIZE_MAX + 1,
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test checksum mismatch
	 */
	result = libvslvm_metadata_read_data(
	          metadata,
	          (const uint8_t *) vslvm_test_metadata_data,
	          metadata_data_size,
	          checksum ^ 0xffffffffUL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test reading when volume group already set
	 */
	result = libvslvm_metadata_read_data(
	          metadata,
	          (const uint8_t *) vslvm_test_metadata_data,
	          metadata_data_size,
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libvslvm_metadata_free(
	          &metadata,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "metadata",
	 metadata );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume_group != NULL )
	{
		libvslvm_volume_group_free(
		 &volume_group,
		 NULL );
	}
	if( metadata != NULL )
	{
		libvslvm_metadata_free(
		 &metadata,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_metadata_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_metadata_read_file_io_handle(
     void )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libvslvm_metadata_t *metadata    = NULL;
	size_t metadata_data_size        = 0;
	uint32_t checksum                = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = libvslvm_metadata_initialize(
	          &metadata,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "metadata",
	 metadata );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	metadata_data_size = narrow_string_length(
	                      vslvm_test_metadata_data );

	result = libvslvm_checksum_calculate_weak_crc32(
	          &checksum,
	          (const uint8_t *) vslvm_test_metadata_data,
	          metadata_data_size,
	          0xf597a6cfUL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          (uint8_t *) vslvm_test_metadata_data,
	          metadata_data_size,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_open(
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvslvm_metadata_read_file_io_handle(
	          metadata,
	          file_io_handle,
	          0,
	          (size64_t) metadata_data_size,
	          checksum,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvslvm_metadata_read_file_io_handle(
	          NULL,
	          file_io_handle,
	          0,
	          (size64_t) metadata_data_size,
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvslvm_metadata_read_file_io_handle(
	          metadata,
	          NULL,
	          0,
	          (size64_t) metadata_data_size,
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvslvm_metadata_read_file_io_handle(
	          metadata,
	          file_io_handle,
	          0,
	          0,
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvslvm_metadata_read_file_io_handle(
	          metadata,
	          file_io_handle,
	          0,
	          (size64_t) MEMORY_MAXIMUM_ALLOCATION_SIZE + 1,
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test short read
	 */
	result = libvslvm_metadata_read_file_io_handle(
	          metadata,
	          file_io_handle,
	          (off64_t) metadata_data_size,
	          (size64_t) metadata_data_size,
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libbfio_handle_close(
	          file_io_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvslvm_metadata_free(
	          &metadata,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "metadata",
	 metadata );

	VSLVM_TEST_ASSERT_IS_NULL(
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
	if( metadata != NULL )
	{
		libvslvm_metadata_free(
		 &metadata,
		 NULL );
	}
	return( 0 );
}

/* Tests error cases of internal metadata section readers
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_metadata_read_sections_error_cases(
     void )
{
	libcerror_error_t *error                                = NULL;
	libvslvm_logical_volume_values_t *logical_volume_values = NULL;
	libvslvm_metadata_t *metadata                           = NULL;
	libvslvm_segment_t *segment                             = NULL;
	libvslvm_volume_group_t *volume_group                   = NULL;
	int line_index                                          = 0;
	int result                                              = 0;

	/* Initialize test
	 */
	result = libvslvm_metadata_initialize(
	          &metadata,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_volume_group_initialize(
	          &volume_group,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_logical_volume_values_initialize(
	          &logical_volume_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_segment_initialize(
	          &segment,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test libvslvm_metadata_read_volume_group error cases
	 */
	result = libvslvm_metadata_read_volume_group(
	          NULL,
	          NULL,
	          0,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_metadata_read_volume_group(
	          metadata,
	          NULL,
	          0,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libvslvm_metadata_read_physical_volumes error cases
	 */
	result = libvslvm_metadata_read_physical_volumes(
	          NULL,
	          volume_group,
	          NULL,
	          0,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_metadata_read_physical_volumes(
	          metadata,
	          NULL,
	          NULL,
	          0,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_metadata_read_physical_volumes(
	          metadata,
	          volume_group,
	          NULL,
	          0,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libvslvm_metadata_read_physical_volume error cases
	 */
	result = libvslvm_metadata_read_physical_volume(
	          NULL,
	          volume_group,
	          NULL,
	          0,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_metadata_read_physical_volume(
	          metadata,
	          NULL,
	          NULL,
	          0,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_metadata_read_physical_volume(
	          metadata,
	          volume_group,
	          NULL,
	          0,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libvslvm_metadata_read_logical_volumes error cases
	 */
	result = libvslvm_metadata_read_logical_volumes(
	          NULL,
	          volume_group,
	          NULL,
	          0,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_metadata_read_logical_volumes(
	          metadata,
	          NULL,
	          NULL,
	          0,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_metadata_read_logical_volumes(
	          metadata,
	          volume_group,
	          NULL,
	          0,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libvslvm_metadata_read_logical_volume error cases
	 */
	result = libvslvm_metadata_read_logical_volume(
	          NULL,
	          volume_group,
	          NULL,
	          0,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_metadata_read_logical_volume(
	          metadata,
	          NULL,
	          NULL,
	          0,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_metadata_read_logical_volume(
	          metadata,
	          volume_group,
	          NULL,
	          0,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libvslvm_metadata_read_segment error cases
	 */
	result = libvslvm_metadata_read_segment(
	          NULL,
	          logical_volume_values,
	          NULL,
	          0,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_metadata_read_segment(
	          metadata,
	          NULL,
	          NULL,
	          0,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_metadata_read_segment(
	          metadata,
	          logical_volume_values,
	          NULL,
	          0,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libvslvm_metadata_read_stripes_list error cases
	 */
	result = libvslvm_metadata_read_stripes_list(
	          NULL,
	          segment,
	          NULL,
	          0,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_metadata_read_stripes_list(
	          metadata,
	          NULL,
	          NULL,
	          0,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_metadata_read_stripes_list(
	          metadata,
	          segment,
	          NULL,
	          0,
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
	result = libvslvm_internal_segment_free(
	          (libvslvm_internal_segment_t **) &segment,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_logical_volume_values_free(
	          &logical_volume_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_internal_volume_group_free(
	          (libvslvm_internal_volume_group_t **) &volume_group,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_metadata_free(
	          &metadata,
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
	if( segment != NULL )
	{
		libvslvm_internal_segment_free(
		 (libvslvm_internal_segment_t **) &segment,
		 NULL );
	}
	if( logical_volume_values != NULL )
	{
		libvslvm_logical_volume_values_free(
		 &logical_volume_values,
		 NULL );
	}
	if( volume_group != NULL )
	{
		libvslvm_internal_volume_group_free(
		 (libvslvm_internal_volume_group_t **) &volume_group,
		 NULL );
	}
	if( metadata != NULL )
	{
		libvslvm_metadata_free(
		 &metadata,
		 NULL );
	}
	return( 0 );
}

/* Tests metadata parsing edge cases, malformed fields, parameter bounds,
 * and memory fault injection
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_metadata_read_edge_cases(
     void )
{
	/* Valid metadata exercising whitespace, trailing spaces, no-'=' lines,
	 * empty values, unknown lines, and single-quoted / spaced stripes
	 */
	const char *rich_metadata =
	    "  testvg {   \n"
	    "\tno_equals_line_in_vg\n"
	    "\tempty_val =\n"
	    "\tid  =  \"123456-1234-1234-1234-1234-1234-123456\"\n"
	    "\tseqno  =  2\n"
	    "\tformat = \"lvm2\"\n"
	    "\textent_size  =  128\n"
	    "\tmax_lv = 0\n"
	    "\tmax_pv = 0\n"
	    "\tphysical_volumes {   \n"
	    "\t\tunknown_pv_section_line   \n"
	    "\t\tpv0 {   \n"
	    "\t\t\tno_equals_line_in_pv\n"
	    "\t\t\tempty_pv_val =\n"
	    "\t\t\tid  =  \"abcdef-1234-5678-9012-3456-7890-123456\"\n"
	    "\t\t\tdevice  =  \"/dev/loop0\"\n"
	    "\t\t\tdev_size = 144\n"
	    "\t\t\tpe_start = 16\n"
	    "\t\t\tpe_count = 1\n"
	    "\t\t}   \n"
	    "\t}   \n"
	    "\tlogical_volumes {   \n"
	    "\t\tunknown_lv_section_line   \n"
	    "\t\tlv0 {   \n"
	    "\t\t\tno_equals_line_in_lv\n"
	    "\t\t\tempty_lv_val =\n"
	    "\t\t\tid  =  \"fedcba-4321-8765-2109-6543-0987-654321\"\n"
	    "\t\t\tsegment_count = 1\n"
	    "\t\t\tsegment1 {   \n"
	    "\t\t\t\tno_equals_line_in_seg\n"
	    "\t\t\t\tempty_seg_val =\n"
	    "\t\t\t\tstart_extent  =  0\n"
	    "\t\t\t\textent_count  =  1\n"
	    "\t\t\t\ttype = \"striped\"\n"
	    "\t\t\t\tstripe_count = 1\n"
	    "\t\t\t\tstripes = [\n"
	    "\t\t\t\t\tno_quote_stripe_line\n"
	    "\t\t\t\t\t\"unterminated_stripe\n"
	    "\t\t\t\t\t\"pv0\" ,\n"
	    "\t\t\t\t\t'pv0'  ,  0   \n"
	    "\t\t\t\t]   \n"
	    "\t\t\t}   \n"
	    "\t\t}   \n"
	    "\t}   \n"
	    "}   \n";

	const char *bad_cases[ 17 ];
	libcerror_error_t *error                            = NULL;
	libvslvm_internal_volume_group_t *internal_vg       = NULL;
	libvslvm_logical_volume_values_t *lv_values         = NULL;
	libvslvm_metadata_t *metadata                       = NULL;
	libvslvm_segment_t *segment                         = NULL;
	libvslvm_volume_group_t *volume_group               = NULL;
	size_t data_size                                    = 0;
	uint32_t checksum                                   = 0;
	int case_index                                      = 0;
	int line_index                                      = 0;
	int result                                          = 0;

#if defined( HAVE_VSLVM_TEST_MEMORY )
	int number_of_malloc_fail_tests                     = 45;
	int test_number                                     = 0;
#endif

	bad_cases[ 0 ]  = "vg0 {\n\tseqno = abc\n}\n";
	bad_cases[ 1 ]  = "vg0 {\n\textent_size = abc\n}\n";
	bad_cases[ 2 ]  = "vg0 {\n\tid = \"short\"\n}\n";
	bad_cases[ 3 ]  = "vg0 {\n\textent_size = 128\n\tphysical_volumes {\n\t\tpv0 {\n\t\t\tid = \"short\"\n\t\t}\n\t}\n}\n";
	bad_cases[ 4 ]  = "vg0 {\n\textent_size = 128\n\tlogical_volumes {\n\t\tlv0 {\n\t\t\tsegment1 {\n\t\t\t\tstripes = invalid\n\t\t\t}\n\t\t}\n\t}\n}\n";
	bad_cases[ 5 ]  = "vg0 {\n\textent_size = 128\n\tphysical_volumes {\n\t\tpv0 {\n\t\t\tdev_size = abc\n\t\t}\n\t}\n}\n";
	bad_cases[ 6 ]  = "vg0 {\n\textent_size = 128\n\tlogical_volumes {\n\t\tlv0 {\n\t\t\tid = \"short\"\n\t\t}\n\t}\n}\n";
	bad_cases[ 7 ]  = "vg0 {\n\textent_size = 128\n\tlogical_volumes {\n\t\tlv0 {\n\t\t\tsegment1 {\n\t\t\t\tstart_extent = abc\n\t\t\t}\n\t\t}\n\t}\n}\n";
	bad_cases[ 8 ]  = "vg0 {\n\textent_size = 128\n\tlogical_volumes {\n\t\tlv0 {\n\t\t\tsegment1 {\n\t\t\t\textent_count = abc\n\t\t\t}\n\t\t}\n\t}\n}\n";
	bad_cases[ 9 ]  = "vg0 {\n\textent_size = 128\n\tlogical_volumes {\n\t\tlv0 {\n\t\t\tsegment1 {\n\t\t\t\tstripes = [\n\t\t\t\t\t\"pv0\", abc\n\t\t\t\t]\n\t\t\t}\n\t\t}\n\t}\n}\n";
	bad_cases[ 10 ] = "vg0 {\n\textent_size = 0\n\tlogical_volumes {\n\t\tlv0 {\n\t\t\tsegment1 {\n\t\t\t\tstart_extent = 0\n\t\t\t}\n\t\t}\n\t}\n}\n";
	bad_cases[ 11 ] = "vg0 {\n\tseqno = 99999999999\n}\n";
	bad_cases[ 12 ] = "vg0 {\n\textent_size = 18446744073709551615\n}\n";
	bad_cases[ 13 ] = "vg0 {\n\textent_size = 128\n\tphysical_volumes {\n\t\tpv0 {\n\t\t\tdev_size = 18446744073709551615\n\t\t}\n\t}\n}\n";
	bad_cases[ 14 ] = "vg0 {\n\textent_size = 128\n\tlogical_volumes {\n\t\tlv0 {\n\t\t\tsegment1 {\n\t\t\t\tstart_extent = 18446744073709551615\n\t\t\t}\n\t\t}\n\t}\n}\n";
	bad_cases[ 15 ] = "vg0 {\n\textent_size = 128\n\tlogical_volumes {\n\t\tlv0 {\n\t\t\tsegment1 {\n\t\t\t\textent_count = 18446744073709551615\n\t\t\t}\n\t\t}\n\t}\n}\n";
	bad_cases[ 16 ] = "vg0 {\n\textent_size = 128\n\tlogical_volumes {\n\t\tlv0 {\n\t\t\tsegment1 {\n\t\t\t\tstripes = [\n\t\t\t\t\t\"pv0\", 18446744073709551615\n\t\t\t\t]\n\t\t\t}\n\t\t}\n\t}\n}\n";

	/* Test rich valid metadata
	 */
	result = libvslvm_metadata_initialize(
	          &metadata,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	data_size = narrow_string_length(
	             rich_metadata );

	result = libvslvm_checksum_calculate_weak_crc32(
	          &checksum,
	          (const uint8_t *) rich_metadata,
	          data_size,
	          0xf597a6cfUL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_metadata_read_data(
	          metadata,
	          (const uint8_t *) rich_metadata,
	          data_size,
	          checksum,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_metadata_free(
	          &metadata,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test malformed metadata snippets
	 */
	for( case_index = 0;
	     case_index < 17;
	     case_index++ )
	{
		result = libvslvm_metadata_initialize(
		          &metadata,
		          &error );

		VSLVM_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		data_size = narrow_string_length(
		             bad_cases[ case_index ] );

		result = libvslvm_checksum_calculate_weak_crc32(
		          &checksum,
		          (const uint8_t *) bad_cases[ case_index ],
		          data_size,
		          0xf597a6cfUL,
		          &error );

		VSLVM_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libvslvm_metadata_read_data(
		          metadata,
		          (const uint8_t *) bad_cases[ case_index ],
		          data_size,
		          checksum,
		          &error );

		VSLVM_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libvslvm_metadata_free(
		          &metadata,
		          &error );

		VSLVM_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test parameter bounds on all internal read_* section functions
	 */
	result = libvslvm_metadata_initialize(
	          &metadata,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_volume_group_initialize(
	          &volume_group,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_logical_volume_values_initialize(
	          &lv_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_segment_initialize(
	          &segment,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test libvslvm_metadata_get_volume_group error cases
	 */
	result = libvslvm_metadata_get_volume_group(
	          NULL,
	          &volume_group,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_metadata_get_volume_group(
	          metadata,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test read_volume_group bounds
	 */
	line_index = 0;

	result = libvslvm_metadata_read_volume_group(
	          metadata,
	          NULL,
	          0,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	line_index = 5;

	result = libvslvm_metadata_read_volume_group(
	          metadata,
	          NULL,
	          1,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	line_index = 0;

	result = libvslvm_metadata_read_volume_group(
	          metadata,
	          NULL,
	          1,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test read_physical_volumes / read_physical_volume / read_logical_volumes / read_logical_volume bounds
	 */
	line_index = 0;

	result = libvslvm_metadata_read_physical_volumes(
	          metadata,
	          volume_group,
	          NULL,
	          0,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	line_index = 5;

	result = libvslvm_metadata_read_physical_volumes(
	          metadata,
	          volume_group,
	          NULL,
	          1,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	line_index = 0;

	result = libvslvm_metadata_read_physical_volumes(
	          metadata,
	          volume_group,
	          NULL,
	          1,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_metadata_read_physical_volume(
	          metadata,
	          volume_group,
	          NULL,
	          0,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	line_index = 5;

	result = libvslvm_metadata_read_physical_volume(
	          metadata,
	          volume_group,
	          NULL,
	          1,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	line_index = 0;

	result = libvslvm_metadata_read_physical_volume(
	          metadata,
	          volume_group,
	          NULL,
	          1,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_metadata_read_logical_volumes(
	          metadata,
	          volume_group,
	          NULL,
	          0,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	line_index = 5;

	result = libvslvm_metadata_read_logical_volumes(
	          metadata,
	          volume_group,
	          NULL,
	          1,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	line_index = 0;

	result = libvslvm_metadata_read_logical_volumes(
	          metadata,
	          volume_group,
	          NULL,
	          1,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_metadata_read_logical_volume(
	          metadata,
	          volume_group,
	          NULL,
	          0,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	line_index = 5;

	result = libvslvm_metadata_read_logical_volume(
	          metadata,
	          volume_group,
	          NULL,
	          1,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	line_index = 0;

	result = libvslvm_metadata_read_logical_volume(
	          metadata,
	          volume_group,
	          NULL,
	          1,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Attach volume_group to metadata so read_segment and read_stripes_list check past volume_group
	 */
	metadata->volume_group = volume_group;
	internal_vg            = (libvslvm_internal_volume_group_t *) volume_group;

	/* extent_size == 0 checks
	 */
	internal_vg->extent_size = 0;

	result = libvslvm_metadata_read_segment(
	          metadata,
	          lv_values,
	          NULL,
	          1,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_metadata_read_stripes_list(
	          metadata,
	          segment,
	          NULL,
	          1,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* extent_size > 0 -> check NULL args and line_index bounds
	 */
	internal_vg->extent_size = 65536;

	result = libvslvm_metadata_read_segment(
	          metadata,
	          NULL,
	          NULL,
	          1,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_metadata_read_segment(
	          metadata,
	          lv_values,
	          NULL,
	          1,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_metadata_read_segment(
	          metadata,
	          lv_values,
	          NULL,
	          0,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	line_index = 5;

	result = libvslvm_metadata_read_segment(
	          metadata,
	          lv_values,
	          NULL,
	          1,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	line_index = 0;

	result = libvslvm_metadata_read_segment(
	          metadata,
	          lv_values,
	          NULL,
	          1,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_metadata_read_stripes_list(
	          metadata,
	          segment,
	          NULL,
	          1,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_metadata_read_stripes_list(
	          metadata,
	          segment,
	          NULL,
	          0,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	line_index = 5;

	result = libvslvm_metadata_read_stripes_list(
	          metadata,
	          segment,
	          NULL,
	          1,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	line_index = 0;

	result = libvslvm_metadata_read_stripes_list(
	          metadata,
	          segment,
	          NULL,
	          2,
	          &line_index,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	metadata->volume_group = NULL;

	result = libvslvm_internal_segment_free(
	          (libvslvm_internal_segment_t **) &segment,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_logical_volume_values_free(
	          &lv_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_internal_volume_group_free(
	          (libvslvm_internal_volume_group_t **) &volume_group,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_metadata_free(
	          &metadata,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_VSLVM_TEST_MEMORY )
	/* Test malloc failures across libvslvm_metadata_read_data
	 */
	data_size = narrow_string_length(
	             rich_metadata );

	result = libvslvm_checksum_calculate_weak_crc32(
	          &checksum,
	          (const uint8_t *) rich_metadata,
	          data_size,
	          0xf597a6cfUL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		result = libvslvm_metadata_initialize(
		          &metadata,
		          &error );

		VSLVM_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		vslvm_test_malloc_attempts_before_fail = test_number;

		result = libvslvm_metadata_read_data(
		          metadata,
		          (const uint8_t *) rich_metadata,
		          data_size,
		          checksum,
		          &error );

		if( vslvm_test_malloc_attempts_before_fail != -1 )
		{
			vslvm_test_malloc_attempts_before_fail = -1;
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
		result = libvslvm_metadata_free(
		          &metadata,
		          &error );

		VSLVM_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#endif /* defined( HAVE_VSLVM_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( segment != NULL )
	{
		libvslvm_internal_segment_free(
		 (libvslvm_internal_segment_t **) &segment,
		 NULL );
	}
	if( lv_values != NULL )
	{
		libvslvm_logical_volume_values_free(
		 &lv_values,
		 NULL );
	}
	if( metadata != NULL )
	{
		if( metadata->volume_group == volume_group )
		{
			metadata->volume_group = NULL;
		}
		libvslvm_metadata_free(
		 &metadata,
		 NULL );
	}
	if( volume_group != NULL )
	{
		libvslvm_internal_volume_group_free(
		 (libvslvm_internal_volume_group_t **) &volume_group,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT ) */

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

#if defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT )

	VSLVM_TEST_RUN(
	 "libvslvm_metadata_initialize",
	 vslvm_test_metadata_initialize );

	VSLVM_TEST_RUN(
	 "libvslvm_metadata_free",
	 vslvm_test_metadata_free );

	VSLVM_TEST_RUN(
	 "libvslvm_metadata_read_data",
	 vslvm_test_metadata_read_data );

	VSLVM_TEST_RUN(
	 "libvslvm_metadata_read_file_io_handle",
	 vslvm_test_metadata_read_file_io_handle );

	VSLVM_TEST_RUN(
	 "libvslvm_metadata_read_sections_error_cases",
	 vslvm_test_metadata_read_sections_error_cases );

	VSLVM_TEST_RUN(
	 "libvslvm_metadata_read_edge_cases",
	 vslvm_test_metadata_read_edge_cases );

	VSLVM_TEST_RUN(
	 "libvslvm_metadata_get_volume_group",
	 vslvm_test_metadata_get_volume_group );

#endif /* defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );
#endif
}

