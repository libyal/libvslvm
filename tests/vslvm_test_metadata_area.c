/*
 * Library metadata_area type test program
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
#include "../libvslvm/libvslvm_definitions.h"
#include "../libvslvm/libvslvm_metadata_area.h"

#if defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT )

/* Tests the libvslvm_metadata_area_initialize function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_metadata_area_initialize(
     void )
{
	libcerror_error_t *error                = NULL;
	libvslvm_metadata_area_t *metadata_area = NULL;
	int result                              = 0;

#if defined( HAVE_VSLVM_TEST_MEMORY )
	int number_of_malloc_fail_tests         = 4;
	int number_of_memset_fail_tests         = 2;
	int test_number                         = 0;
#endif

	/* Test regular cases
	 */
	result = libvslvm_metadata_area_initialize(
	          &metadata_area,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "metadata_area",
	 metadata_area );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvslvm_metadata_area_free(
	          &metadata_area,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "metadata_area",
	 metadata_area );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvslvm_metadata_area_initialize(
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

	metadata_area = (libvslvm_metadata_area_t *) 0x12345678UL;

	result = libvslvm_metadata_area_initialize(
	          &metadata_area,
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

	metadata_area = NULL;

#if defined( HAVE_VSLVM_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libvslvm_metadata_area_initialize with malloc failing
		 */
		vslvm_test_malloc_attempts_before_fail = test_number;

		result = libvslvm_metadata_area_initialize(
		          &metadata_area,
		          &error );

		if( vslvm_test_malloc_attempts_before_fail != -1 )
		{
			vslvm_test_malloc_attempts_before_fail = -1;

			if( metadata_area != NULL )
			{
				libvslvm_metadata_area_free(
				 &metadata_area,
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
			 "metadata_area",
			 metadata_area );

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
		/* Test libvslvm_metadata_area_initialize with memset failing
		 */
		vslvm_test_memset_attempts_before_fail = test_number;

		result = libvslvm_metadata_area_initialize(
		          &metadata_area,
		          &error );

		if( vslvm_test_memset_attempts_before_fail != -1 )
		{
			vslvm_test_memset_attempts_before_fail = -1;

			if( metadata_area != NULL )
			{
				libvslvm_metadata_area_free(
				 &metadata_area,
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
			 "metadata_area",
			 metadata_area );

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
	if( metadata_area != NULL )
	{
		libvslvm_metadata_area_free(
		 &metadata_area,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_metadata_area_free function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_metadata_area_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvslvm_metadata_area_free(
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

/* Tests the libvslvm_metadata_area_read_data function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_metadata_area_read_data(
     void )
{
	uint8_t metadata_area_data[ 512 ];

	libcerror_error_t *error                = NULL;
	libvslvm_metadata_area_t *metadata_area = NULL;
	void *memcpy_result                     = NULL;
	void *memset_result                     = NULL;
	uint32_t checksum                       = 0;
	int result                              = 0;

#if defined( HAVE_VSLVM_TEST_MEMORY )
	int number_of_malloc_fail_tests         = 8;
	int test_number                         = 0;
#endif

	/* Initialize test
	 */
	result = libvslvm_metadata_area_initialize(
	          &metadata_area,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "metadata_area",
	 metadata_area );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memset_result = memory_set(
	                 metadata_area_data,
	                 0,
	                 512 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memcpy_result = memory_copy(
	                 &( metadata_area_data[ 4 ] ),
	                 "\x20LVM2\x20x[5A%r0N*>",
	                 16 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );
	byte_stream_copy_from_uint32_little_endian(
	 &( metadata_area_data[ 20 ] ),
	 (uint32_t) 1 );

	byte_stream_copy_from_uint64_little_endian(
	 &( metadata_area_data[ 24 ] ),
	 (uint64_t) 4096 );

	byte_stream_copy_from_uint64_little_endian(
	 &( metadata_area_data[ 32 ] ),
	 (uint64_t) 1044480 );

	/* First raw location descriptor (active)
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( metadata_area_data[ 40 ] ),
	 (uint64_t) 512 );

	byte_stream_copy_from_uint64_little_endian(
	 &( metadata_area_data[ 48 ] ),
	 (uint64_t) 1024 );

	byte_stream_copy_from_uint32_little_endian(
	 &( metadata_area_data[ 56 ] ),
	 (uint32_t) 0x12345678UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( metadata_area_data[ 60 ] ),
	 (uint32_t) 0 );

	/* Second raw location descriptor (ignored)
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( metadata_area_data[ 64 ] ),
	 (uint64_t) 1536 );

	byte_stream_copy_from_uint64_little_endian(
	 &( metadata_area_data[ 72 ] ),
	 (uint64_t) 512 );

	byte_stream_copy_from_uint32_little_endian(
	 &( metadata_area_data[ 80 ] ),
	 (uint32_t) 0 );

	byte_stream_copy_from_uint32_little_endian(
	 &( metadata_area_data[ 84 ] ),
	 (uint32_t) LIBVSLVM_RAW_LOCATION_DESCRIPTOR_FLAG_IGNORE );

	result = libvslvm_checksum_calculate_weak_crc32(
	          &checksum,
	          &( metadata_area_data[ 4 ] ),
	          508,
	          0xf597a6cfUL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	byte_stream_copy_from_uint32_little_endian(
	 metadata_area_data,
	 checksum );

	/* Test regular cases
	 */
	result = libvslvm_metadata_area_read_data(
	          metadata_area,
	          metadata_area_data,
	          512,
	          4096,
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
	result = libvslvm_metadata_area_read_data(
	          NULL,
	          metadata_area_data,
	          512,
	          4096,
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

	result = libvslvm_metadata_area_read_data(
	          metadata_area,
	          NULL,
	          512,
	          4096,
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

	result = libvslvm_metadata_area_read_data(
	          metadata_area,
	          metadata_area_data,
	          256,
	          4096,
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
	metadata_area_data[ 0 ] ^= 0xff;

	result = libvslvm_metadata_area_read_data(
	          metadata_area,
	          metadata_area_data,
	          512,
	          4096,
	          &error );

	metadata_area_data[ 0 ] ^= 0xff;

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test invalid signature
	 */
	metadata_area_data[ 4 ] = 'X';

	result = libvslvm_metadata_area_read_data(
	          metadata_area,
	          metadata_area_data,
	          512,
	          4096,
	          &error );

	metadata_area_data[ 4 ] = 0x20;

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
	/* Test malloc failures during libvslvm_metadata_area_read_data
	 */
	byte_stream_copy_from_uint32_little_endian(
	 metadata_area_data,
	 checksum );

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		result = libvslvm_metadata_area_free(
		          &metadata_area,
		          &error );

		VSLVM_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libvslvm_metadata_area_initialize(
		          &metadata_area,
		          &error );

		VSLVM_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		vslvm_test_malloc_attempts_before_fail = test_number;

		result = libvslvm_metadata_area_read_data(
		          metadata_area,
		          metadata_area_data,
		          512,
		          4096,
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
	}
#endif /* defined( HAVE_VSLVM_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libvslvm_metadata_area_free(
	          &metadata_area,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "metadata_area",
	 metadata_area );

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
	if( metadata_area != NULL )
	{
		libvslvm_metadata_area_free(
		 &metadata_area,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_metadata_area_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_metadata_area_read_file_io_handle(
     void )
{
	uint8_t metadata_area_data[ 512 ];

	libbfio_handle_t *file_io_handle        = NULL;
	libcerror_error_t *error                = NULL;
	libvslvm_metadata_area_t *metadata_area = NULL;
	void *memcpy_result                     = NULL;
	void *memset_result                     = NULL;
	uint32_t checksum                       = 0;
	int result                              = 0;

	/* Initialize test
	 */
	result = libvslvm_metadata_area_initialize(
	          &metadata_area,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "metadata_area",
	 metadata_area );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memset_result = memory_set(
	                 metadata_area_data,
	                 0,
	                 512 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memcpy_result = memory_copy(
	                 &( metadata_area_data[ 4 ] ),
	                 "\x20LVM2\x20x[5A%r0N*>",
	                 16 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );
	result = libvslvm_checksum_calculate_weak_crc32(
	          &checksum,
	          &( metadata_area_data[ 4 ] ),
	          508,
	          0xf597a6cfUL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	byte_stream_copy_from_uint32_little_endian(
	 metadata_area_data,
	 checksum );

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
	          metadata_area_data,
	          512,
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
	result = libvslvm_metadata_area_read_file_io_handle(
	          metadata_area,
	          file_io_handle,
	          0,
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
	result = libvslvm_metadata_area_read_file_io_handle(
	          NULL,
	          file_io_handle,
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

	result = libvslvm_metadata_area_read_file_io_handle(
	          metadata_area,
	          NULL,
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

	result = libvslvm_metadata_area_read_file_io_handle(
	          metadata_area,
	          file_io_handle,
	          256,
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

	/* Test invalid data in file IO handle
	 */
	metadata_area_data[ 4 ] = 'X';

	result = libvslvm_metadata_area_read_file_io_handle(
	          metadata_area,
	          file_io_handle,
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

	result = libvslvm_metadata_area_free(
	          &metadata_area,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "metadata_area",
	 metadata_area );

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
	if( metadata_area != NULL )
	{
		libvslvm_metadata_area_free(
		 &metadata_area,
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
	 "libvslvm_metadata_area_initialize",
	 vslvm_test_metadata_area_initialize );

	VSLVM_TEST_RUN(
	 "libvslvm_metadata_area_free",
	 vslvm_test_metadata_area_free );

	VSLVM_TEST_RUN(
	 "libvslvm_metadata_area_read_data",
	 vslvm_test_metadata_area_read_data );

	VSLVM_TEST_RUN(
	 "libvslvm_metadata_area_read_file_io_handle",
	 vslvm_test_metadata_area_read_file_io_handle );

#endif /* defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );
#endif
}

