/*
 * Tools info_handle type test program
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

#include "vslvm_test_libcerror.h"
#include "vslvm_test_libvslvm.h"
#include "vslvm_test_macros.h"
#include "vslvm_test_memory.h"
#include "vslvm_test_unused.h"

#include "../vslvmtools/info_handle.h"

/* Calculates the LVM2 weak CRC-32 checksum of a buffer
 * Returns the checksum value
 */
static uint32_t vslvm_test_tools_info_handle_calculate_crc32(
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

/* Creates a synthetic LVM2 image file for testing
 * Returns 1 if successful or -1 on error
 */
static int vslvm_test_tools_info_handle_create_test_file(
            const char *filename )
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

	FILE *stream               = NULL;
	uint8_t *image_data        = NULL;
	size_t image_data_size     = 73728;
	size_t metadata_size       = 0;
	size_t write_count         = 0;
	uint32_t mda_checksum      = 0;
	uint32_t metadata_checksum = 0;
	uint32_t pv_checksum       = 0;

	image_data = (uint8_t *) memory_allocate(
	                          image_data_size );

	if( image_data == NULL )
	{
		return( -1 );
	}
	if( memory_set(
	     image_data,
	     0,
	     image_data_size ) == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     &( image_data[ 512 ] ),
	     "LABELONE",
	     8 ) == NULL )
	{
		goto on_error;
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
		goto on_error;
	}
	if( memory_copy(
	     &( image_data[ 544 ] ),
	     "abcdef12345678901234567890123456",
	     32 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 576 ] ),
	 (uint64_t) image_data_size );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 584 ] ),
	 (uint64_t) 8192 );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 616 ] ),
	 (uint64_t) 4096 );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 624 ] ),
	 (uint64_t) 4096 );

	pv_checksum = vslvm_test_tools_info_handle_calculate_crc32(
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
		goto on_error;
	}
	metadata_checksum = vslvm_test_tools_info_handle_calculate_crc32(
	                     &( image_data[ 4608 ] ),
	                     metadata_size );

	if( memory_copy(
	     &( image_data[ 4100 ] ),
	     "\x20LVM2\x20x[5A%r0N*>",
	     16 ) == NULL )
	{
		goto on_error;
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

	mda_checksum = vslvm_test_tools_info_handle_calculate_crc32(
	                &( image_data[ 4100 ] ),
	                508 );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 4096 ] ),
	 mda_checksum );

	stream = file_stream_open(
	          filename,
	          FILE_STREAM_BINARY_OPEN_WRITE );

	if( stream == NULL )
	{
		goto on_error;
	}
	write_count = file_stream_write(
	               stream,
	               image_data,
	               image_data_size );

	if( file_stream_close(
	     stream ) != 0 )
	{
		stream = NULL;

		goto on_error;
	}
	stream = NULL;

	memory_free(
	 image_data );

	if( write_count != image_data_size )
	{
		return( -1 );
	}
	return( 1 );

on_error:
	if( stream != NULL )
	{
		file_stream_close(
		 stream );
	}
	if( image_data != NULL )
	{
		memory_free(
		 image_data );
	}
	return( -1 );
}

/* Tests the vslvmtools_system_string_copy_from_64_bit_in_decimal function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_tools_system_string_copy_from_64_bit_in_decimal(
     void )
{
	libcerror_error_t *error = NULL;
	uint64_t value_64bit     = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = vslvmtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12345" ),
	          6,
	          &value_64bit,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 12345 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = vslvmtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "+42" ),
	          4,
	          &value_64bit,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 42 );

	result = vslvmtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "-1" ),
	          3,
	          &value_64bit,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) -1 );

	/* Test error cases
	 */
	result = vslvmtools_system_string_copy_from_64_bit_in_decimal(
	          NULL,
	          6,
	          &value_64bit,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = vslvmtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12345" ),
	          (size_t) SSIZE_MAX + 1,
	          &value_64bit,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = vslvmtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12345" ),
	          6,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = vslvmtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "1234567890123456789012" ),
	          23,
	          &value_64bit,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = vslvmtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12a" ),
	          4,
	          &value_64bit,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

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

/* Tests the info_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_VSLVM_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_initialize(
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

	info_handle = (info_handle_t *) 0x12345678UL;

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	info_handle = NULL;

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_VSLVM_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test info_handle_initialize with malloc failing
		 */
		vslvm_test_malloc_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( vslvm_test_malloc_attempts_before_fail != -1 )
		{
			vslvm_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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
		/* Test info_handle_initialize with memset failing
		 */
		vslvm_test_memset_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( vslvm_test_memset_attempts_before_fail != -1 )
		{
			vslvm_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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
int vslvm_test_tools_info_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = info_handle_free(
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

/* Tests info_handle open, fprint, signal_abort, set_volume_offset, and close
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_tools_info_handle_operations(
     void )
{
	const char *test_filename               = "vslvm_test_tools_info_handle.tmp";
	FILE *notify_stream                     = NULL;
	info_handle_t *info_handle              = NULL;
	libcerror_error_t *error                = NULL;
	libvslvm_logical_volume_t *logical_vol  = NULL;
	libvslvm_physical_volume_t *phys_vol    = NULL;
	libvslvm_segment_t *segment             = NULL;
	libvslvm_stripe_t *stripe               = NULL;
	libvslvm_volume_group_t *volume_group   = NULL;
	int result                              = 0;

#if defined( HAVE_VSLVM_TEST_MEMORY )
	int number_of_malloc_fail_tests         = 120;
	int number_of_memcpy_fail_tests         = 20;
	int test_number                         = 0;
#endif

	result = vslvm_test_tools_info_handle_create_test_file(
	          test_filename );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	notify_stream = tmpfile();

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->notify_stream = notify_stream;

	/* Test signal_abort before open and error case
	 */
	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->abort = 0;

	result = info_handle_signal_abort(
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_volume_offset regular and error cases
	 */
	result = info_handle_set_volume_offset(
	          info_handle,
	          _SYSTEM_STRING( "0" ),
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_volume_offset(
	          NULL,
	          _SYSTEM_STRING( "0" ),
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_volume_offset(
	          info_handle,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_volume_offset(
	          info_handle,
	          _SYSTEM_STRING( "invalid" ),
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test close_input before open
	 */
	result = info_handle_close_input(
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_close_input(
	          info_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	info_handle->physical_volume_file_io_pool = (libbfio_pool_t *) 0x12345678UL;

	result = info_handle_close_input(
	          info_handle,
	          &error );

	info_handle->physical_volume_file_io_pool = NULL;

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	info_handle->input_handle = (libvslvm_handle_t *) 0x12345678UL;

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "vslvm_test_tools_info_handle.tmp" ),
	          &error );

	info_handle->input_handle = NULL;

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test open_input error cases
	 */
	result = info_handle_open_input(
	          NULL,
	          _SYSTEM_STRING( "vslvm_test_tools_info_handle.tmp" ),
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_open_input(
	          info_handle,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "nonexistent_vslvm_info_test.raw" ),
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

		result = info_handle_open_input(
		          info_handle,
		          _SYSTEM_STRING( "vslvm_test_tools_info_handle.tmp" ),
		          &error );

		if( vslvm_test_malloc_attempts_before_fail != -1 )
		{
			vslvm_test_malloc_attempts_before_fail = -1;

			if( info_handle->physical_volume_file_io_pool != NULL )
			{
				info_handle_close_input(
				 info_handle,
				 NULL );
			}
			break;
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
#endif /* defined( HAVE_VSLVM_TEST_MEMORY ) */

	/* Test open_input regular case
	 */
	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "vslvm_test_tools_info_handle.tmp" ),
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open_input when already open
	 */
	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "vslvm_test_tools_info_handle.tmp" ),
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test signal_abort while open
	 */
	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test info_handle_fprint regular case (covers VG, PV, LV, segment, stripe)
	 */
	result = info_handle_fprint(
	          info_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_VSLVM_TEST_MEMORY )
	/* Test info_handle_fprint with malloc failing across all sub-printers
	 */
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		vslvm_test_malloc_attempts_before_fail = test_number;

		result = info_handle_fprint(
		          info_handle,
		          &error );

		if( vslvm_test_malloc_attempts_before_fail != -1 )
		{
			vslvm_test_malloc_attempts_before_fail = -1;

			break;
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
	for( test_number = 0;
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		vslvm_test_memcpy_attempts_before_fail = test_number;

		result = info_handle_fprint(
		          info_handle,
		          &error );

		if( vslvm_test_memcpy_attempts_before_fail != -1 )
		{
			vslvm_test_memcpy_attempts_before_fail = -1;

			break;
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
#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_VSLVM_TEST_MEMORY ) */

	/* Test fprint error cases with NULL arguments
	 */
	result = info_handle_fprint(
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_volume_group_fprint(
	          NULL,
	          volume_group,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_volume_group_fprint(
	          info_handle,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_physical_volume_fprint(
	          NULL,
	          0,
	          phys_vol,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_physical_volume_fprint(
	          info_handle,
	          0,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_logical_volume_fprint(
	          NULL,
	          0,
	          logical_vol,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_logical_volume_fprint(
	          info_handle,
	          0,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_segment_fprint(
	          NULL,
	          0,
	          segment,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_segment_fprint(
	          info_handle,
	          0,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_stripe_fprint(
	          NULL,
	          0,
	          stripe,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_stripe_fprint(
	          info_handle,
	          0,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test close_input and free
	 */
	result = info_handle_close_input(
	          info_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test info_handle_free closing an open handle automatically
	 */
	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "vslvm_test_tools_info_handle.tmp" ),
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_free(
	          &info_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_stream_close(
	 notify_stream );

	notify_stream = NULL;

	remove(
	 test_filename );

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
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	remove(
	 test_filename );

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
	 "vslvmtools_system_string_copy_from_64_bit_in_decimal",
	 vslvm_test_tools_system_string_copy_from_64_bit_in_decimal );

	VSLVM_TEST_RUN(
	 "info_handle_initialize",
	 vslvm_test_tools_info_handle_initialize );

	VSLVM_TEST_RUN(
	 "info_handle_free",
	 vslvm_test_tools_info_handle_free );

	VSLVM_TEST_RUN(
	 "info_handle_operations",
	 vslvm_test_tools_info_handle_operations );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
