/*
 * Library logical_volume type test program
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

#include "../libvslvm/libvslvm_data_area_descriptor.h"
#include "../libvslvm/libvslvm_io_handle.h"
#include "../libvslvm/libvslvm_logical_volume.h"
#include "../libvslvm/libvslvm_logical_volume_values.h"
#include "../libvslvm/libvslvm_physical_volume.h"
#include "../libvslvm/libvslvm_segment.h"
#include "../libvslvm/libvslvm_stripe.h"
#include "../libvslvm/libvslvm_volume_group.h"

/* Tests the libvslvm_logical_volume_free function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_logical_volume_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvslvm_logical_volume_free(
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

#if defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT )

/* Helper to set up a logical volume backed by an in-memory 64 KiB physical volume
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_logical_volume_setup(
     uint8_t *backing_data,
     size_t backing_data_size,
     libvslvm_io_handle_t **io_handle,
     libvslvm_volume_group_t **volume_group,
     libbfio_pool_t **file_io_pool,
     libvslvm_logical_volume_values_t **logical_volume_values,
     libvslvm_logical_volume_t **logical_volume )
{
	const char *test_identifier                           = "fedcba-4321-8765-2109-6543-0987-654321";
	libbfio_handle_t *file_io_handle                      = NULL;
	libcerror_error_t *error                              = NULL;
	libvslvm_data_area_descriptor_t *data_area_descriptor = NULL;
	libvslvm_physical_volume_t *physical_volume           = NULL;
	libvslvm_segment_t *segment                           = NULL;
	libvslvm_stripe_t *stripe                             = NULL;
	size_t byte_index                                     = 0;
	int entry_index                                       = 0;
	int result                                            = 0;

	for( byte_index = 0;
	     byte_index < backing_data_size;
	     byte_index++ )
	{
		backing_data[ byte_index ] = (uint8_t) ( ( byte_index * 7 + 3 ) & 0xff );
	}
	result = libvslvm_io_handle_initialize(
	          io_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_volume_group_initialize(
	          volume_group,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_physical_volume_initialize(
	          &physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_physical_volume_set_name(
	          physical_volume,
	          "pv0",
	          4,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_data_area_descriptor_initialize(
	          &data_area_descriptor,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_data_area_descriptor_set(
	          data_area_descriptor,
	          0,
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_append_entry(
	          ( (libvslvm_internal_physical_volume_t *) physical_volume )->data_area_descriptors_array,
	          &entry_index,
	          (intptr_t *) data_area_descriptor,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	data_area_descriptor = NULL;

	result = libvslvm_volume_group_append_physical_volume(
	          *volume_group,
	          physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	physical_volume = NULL;

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          backing_data,
	          backing_data_size,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_initialize(
	          file_io_pool,
	          0,
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_append_handle(
	          *file_io_pool,
	          &entry_index,
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_io_handle = NULL;

	result = libvslvm_logical_volume_values_initialize(
	          logical_volume_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_logical_volume_values_set_name(
	          *logical_volume_values,
	          "lv0",
	          4,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_logical_volume_values_set_identifier(
	          *logical_volume_values,
	          test_identifier,
	          39,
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

	( (libvslvm_internal_segment_t *) segment )->offset = 0;
	( (libvslvm_internal_segment_t *) segment )->size   = (size64_t) backing_data_size;

	result = libvslvm_stripe_initialize(
	          &stripe,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_internal_stripe_set_physical_volume_name(
	          (libvslvm_internal_stripe_t *) stripe,
	          "pv0",
	          4,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_stripe_set_data_area_offset(
	          stripe,
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_segment_append_stripe(
	          segment,
	          stripe,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	stripe = NULL;

	result = libvslvm_logical_volume_values_append_segment(
	          *logical_volume_values,
	          segment,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	segment = NULL;

	result = libvslvm_logical_volume_initialize(
	          logical_volume,
	          *io_handle,
	          *volume_group,
	          *file_io_pool,
	          *logical_volume_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "logical_volume",
	 *logical_volume );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( stripe != NULL )
	{
		libvslvm_internal_stripe_free(
		 (libvslvm_internal_stripe_t **) &stripe,
		 NULL );
	}
	if( segment != NULL )
	{
		libvslvm_internal_segment_free(
		 (libvslvm_internal_segment_t **) &segment,
		 NULL );
	}
	if( data_area_descriptor != NULL )
	{
		libvslvm_data_area_descriptor_free(
		 &data_area_descriptor,
		 NULL );
	}
	if( physical_volume != NULL )
	{
		libvslvm_internal_physical_volume_free(
		 (libvslvm_internal_physical_volume_t **) &physical_volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_logical_volume_initialize function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_logical_volume_initialize(
     void )
{
	uint8_t backing_data[ 65536 ];

	libbfio_pool_t *file_io_pool                                = NULL;
	libcerror_error_t *error                                    = NULL;
	libvslvm_io_handle_t *io_handle                             = NULL;
	libvslvm_logical_volume_t *logical_volume                   = NULL;
	libvslvm_logical_volume_values_t *bad_logical_volume_values = NULL;
	libvslvm_logical_volume_values_t *logical_volume_values     = NULL;
	libvslvm_segment_t *bad_segment                             = NULL;
	libvslvm_stripe_t *bad_stripe                               = NULL;
	libvslvm_volume_group_t *volume_group                       = NULL;
	int result                                                  = 0;

	/* Test regular initialization and free
	 */
	result = vslvm_test_logical_volume_setup(
	          backing_data,
	          65536,
	          &io_handle,
	          &volume_group,
	          &file_io_pool,
	          &logical_volume_values,
	          &logical_volume );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libvslvm_logical_volume_initialize(
	          NULL,
	          io_handle,
	          volume_group,
	          file_io_pool,
	          logical_volume_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_logical_volume_initialize(
	          &logical_volume,
	          io_handle,
	          volume_group,
	          file_io_pool,
	          logical_volume_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_logical_volume_free(
	          &logical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_logical_volume_initialize(
	          &logical_volume,
	          io_handle,
	          volume_group,
	          file_io_pool,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test unsupported number of stripes (0 stripes)
	 */
	result = libvslvm_logical_volume_values_initialize(
	          &bad_logical_volume_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_segment_initialize(
	          &bad_segment,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_logical_volume_values_append_segment(
	          bad_logical_volume_values,
	          bad_segment,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_logical_volume_initialize(
	          &logical_volume,
	          io_handle,
	          volume_group,
	          file_io_pool,
	          bad_logical_volume_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test stripe referencing unknown physical volume name
	 */
	result = libvslvm_stripe_initialize(
	          &bad_stripe,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_internal_stripe_set_physical_volume_name(
	          (libvslvm_internal_stripe_t *) bad_stripe,
	          "missing_pv",
	          11,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_segment_append_stripe(
	          bad_segment,
	          bad_stripe,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	bad_stripe  = NULL;
	bad_segment = NULL;

	result = libvslvm_logical_volume_initialize(
	          &logical_volume,
	          io_handle,
	          volume_group,
	          file_io_pool,
	          bad_logical_volume_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_logical_volume_values_free(
	          &bad_logical_volume_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Clean up
	 */
	libvslvm_logical_volume_values_free(
	 &logical_volume_values,
	 NULL );
	libbfio_pool_free(
	 &file_io_pool,
	 NULL );
	libvslvm_internal_volume_group_free(
	 (libvslvm_internal_volume_group_t **) &volume_group,
	 NULL );
	libvslvm_io_handle_free(
	 &io_handle,
	 NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( bad_stripe != NULL )
	{
		libvslvm_internal_stripe_free(
		 (libvslvm_internal_stripe_t **) &bad_stripe,
		 NULL );
	}
	if( bad_logical_volume_values != NULL )
	{
		libvslvm_logical_volume_values_free(
		 &bad_logical_volume_values,
		 NULL );
	}
	if( logical_volume != NULL )
	{
		libvslvm_logical_volume_free(
		 &logical_volume,
		 NULL );
	}
	if( logical_volume_values != NULL )
	{
		libvslvm_logical_volume_values_free(
		 &logical_volume_values,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( volume_group != NULL )
	{
		libvslvm_internal_volume_group_free(
		 (libvslvm_internal_volume_group_t **) &volume_group,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libvslvm_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests reading, seeking, and property getters of libvslvm_logical_volume
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_logical_volume_read_seek_and_getters(
     void )
{
	uint8_t backing_data[ 65536 ];
	uint8_t read_buffer[ 512 ];
	char string_buffer[ 64 ];

	const char *expected_identifier                         = "fedcba-4321-8765-2109-6543-0987-654321";
	libbfio_pool_t *file_io_pool                            = NULL;
	libcerror_error_t *error                                = NULL;
	libvslvm_io_handle_t *io_handle                         = NULL;
	libvslvm_logical_volume_t *logical_volume               = NULL;
	libvslvm_logical_volume_values_t *logical_volume_values = NULL;
	libvslvm_segment_t *segment                             = NULL;
	libvslvm_volume_group_t *volume_group                   = NULL;
	off64_t offset                                          = 0;
	size64_t size                                           = 0;
	size_t string_size                                      = 0;
	ssize_t read_count                                      = 0;
	int number_of_segments                                  = 0;
	int result                                              = 0;

	/* Initialize test
	 */
	result = vslvm_test_logical_volume_setup(
	          backing_data,
	          65536,
	          &io_handle,
	          &volume_group,
	          &file_io_pool,
	          &logical_volume_values,
	          &logical_volume );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_size
	 */
	result = libvslvm_logical_volume_get_size(
	          logical_volume,
	          &size,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (size64_t) 65536 );

	result = libvslvm_logical_volume_get_size(
	          NULL,
	          &size,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_logical_volume_get_size(
	          logical_volume,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test read_buffer and get_offset
	 */
	read_count = libvslvm_logical_volume_read_buffer(
	              logical_volume,
	              read_buffer,
	              0,
	              &error );

	VSLVM_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 0 );

	read_count = libvslvm_logical_volume_read_buffer(
	              logical_volume,
	              read_buffer,
	              512,
	              &error );

	VSLVM_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 512 );

	result = memory_compare(
	          read_buffer,
	          backing_data,
	          512 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libvslvm_logical_volume_get_offset(
	          logical_volume,
	          &offset,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) 512 );

	/* Test read_buffer_at_offset
	 */
	read_count = libvslvm_logical_volume_read_buffer_at_offset(
	              logical_volume,
	              read_buffer,
	              256,
	              1024,
	              &error );

	VSLVM_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 256 );

	result = memory_compare(
	          read_buffer,
	          &( backing_data[ 1024 ] ),
	          256 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test read at end of volume (clamping & EOF)
	 */
	read_count = libvslvm_logical_volume_read_buffer_at_offset(
	              logical_volume,
	              read_buffer,
	              512,
	              65536 - 128,
	              &error );

	VSLVM_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 128 );

	read_count = libvslvm_logical_volume_read_buffer(
	              logical_volume,
	              read_buffer,
	              512,
	              &error );

	VSLVM_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 0 );

	/* Test seek_offset (SEEK_SET, SEEK_CUR, SEEK_END)
	 */
	offset = libvslvm_logical_volume_seek_offset(
	          logical_volume,
	          100,
	          SEEK_SET,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) 100 );

	offset = libvslvm_logical_volume_seek_offset(
	          logical_volume,
	          50,
	          SEEK_CUR,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) 150 );

	offset = libvslvm_logical_volume_seek_offset(
	          logical_volume,
	          -16,
	          SEEK_END,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) ( 65536 - 16 ) );

	/* Test read/seek/get_offset error cases
	 */
	read_count = libvslvm_logical_volume_read_buffer(
	              NULL,
	              read_buffer,
	              512,
	              &error );

	VSLVM_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libvslvm_logical_volume_read_buffer_at_offset(
	              NULL,
	              read_buffer,
	              512,
	              0,
	              &error );

	VSLVM_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libvslvm_logical_volume_read_buffer_at_offset(
	              logical_volume,
	              read_buffer,
	              512,
	              -1,
	              &error );

	VSLVM_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libvslvm_logical_volume_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libvslvm_logical_volume_seek_offset(
	          logical_volume,
	          0,
	          -1,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libvslvm_logical_volume_seek_offset(
	          logical_volume,
	          -1,
	          SEEK_SET,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_logical_volume_get_offset(
	          NULL,
	          &offset,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_logical_volume_get_offset(
	          logical_volume,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test name and identifier getters
	 */
	result = libvslvm_logical_volume_get_name_size(
	          logical_volume,
	          &string_size,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 (size_t) 4 );

	result = libvslvm_logical_volume_get_name(
	          logical_volume,
	          string_buffer,
	          64,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = narrow_string_compare(
	          string_buffer,
	          "lv0",
	          4 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libvslvm_logical_volume_get_identifier_size(
	          logical_volume,
	          &string_size,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 (size_t) 39 );

	result = libvslvm_logical_volume_get_identifier(
	          logical_volume,
	          string_buffer,
	          64,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = narrow_string_compare(
	          string_buffer,
	          expected_identifier,
	          39 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test name/identifier getter error cases
	 */
	result = libvslvm_logical_volume_get_name_size(
	          NULL,
	          &string_size,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_logical_volume_get_name(
	          NULL,
	          string_buffer,
	          64,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_logical_volume_get_identifier_size(
	          NULL,
	          &string_size,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_logical_volume_get_identifier(
	          NULL,
	          string_buffer,
	          64,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test segment getters
	 */
	result = libvslvm_logical_volume_get_number_of_segments(
	          logical_volume,
	          &number_of_segments,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "number_of_segments",
	 number_of_segments,
	 1 );

	result = libvslvm_logical_volume_get_segment(
	          logical_volume,
	          0,
	          &segment,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "segment",
	 segment );

	result = libvslvm_segment_free(
	          &segment,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_logical_volume_get_number_of_segments(
	          NULL,
	          &number_of_segments,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_logical_volume_get_segment(
	          NULL,
	          0,
	          &segment,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test read_chunk_data error cases
	 */
	result = libvslvm_logical_volume_read_chunk_data(
	          NULL,
	          file_io_pool,
	          NULL,
	          NULL,
	          0,
	          0,
	          0,
	          0,
	          0,
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libvslvm_logical_volume_free(
	          &logical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libvslvm_logical_volume_values_free(
	 &logical_volume_values,
	 NULL );
	libbfio_pool_free(
	 &file_io_pool,
	 NULL );
	libvslvm_internal_volume_group_free(
	 (libvslvm_internal_volume_group_t **) &volume_group,
	 NULL );
	libvslvm_io_handle_free(
	 &io_handle,
	 NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( segment != NULL )
	{
		libvslvm_segment_free(
		 &segment,
		 NULL );
	}
	if( logical_volume != NULL )
	{
		libvslvm_logical_volume_free(
		 &logical_volume,
		 NULL );
	}
	if( logical_volume_values != NULL )
	{
		libvslvm_logical_volume_values_free(
		 &logical_volume_values,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( volume_group != NULL )
	{
		libvslvm_internal_volume_group_free(
		 (libvslvm_internal_volume_group_t **) &volume_group,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libvslvm_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests logical volume error paths and memory fault injection
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_logical_volume_error_and_memory_paths(
     void )
{
	uint8_t backing_data[ 65536 ];
	uint8_t read_buffer[ 64 ];
	char small_string[ 2 ];

	libbfio_handle_t *short_handle                       = NULL;
	libbfio_pool_t *file_io_pool                         = NULL;
	libbfio_pool_t *short_pool                           = NULL;
	libcerror_error_t *error                             = NULL;
	libvslvm_io_handle_t *io_handle                      = NULL;
	libvslvm_logical_volume_t *logical_volume            = NULL;
	libvslvm_logical_volume_t *test_lv                   = NULL;
	libvslvm_logical_volume_values_t *bad_lv_values      = NULL;
	libvslvm_logical_volume_values_t *lv_values          = NULL;
	libvslvm_segment_t *bad_segment                      = NULL;
	libvslvm_segment_t *segment                          = NULL;
	libvslvm_stripe_t *bad_stripe                        = NULL;
	libvslvm_volume_group_t *volume_group                = NULL;
	off64_t offset                                       = 0;
	size_t string_size                                   = 0;
	ssize_t read_count                                   = 0;
	int entry_index                                      = 0;
	int number_of_segments                               = 0;
	int result                                           = 0;

#if defined( HAVE_VSLVM_TEST_MEMORY )
	int number_of_malloc_fail_tests                      = 18;
	int test_number                                      = 0;
#endif

	result = vslvm_test_logical_volume_setup(
	          backing_data,
	          65536,
	          &io_handle,
	          &volume_group,
	          &file_io_pool,
	          &lv_values,
	          &logical_volume );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_VSLVM_TEST_MEMORY )
	/* Test libvslvm_logical_volume_initialize with malloc failing
	 */
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		vslvm_test_malloc_attempts_before_fail = test_number;

		result = libvslvm_logical_volume_initialize(
		          &test_lv,
		          io_handle,
		          volume_group,
		          file_io_pool,
		          lv_values,
		          &error );

		if( vslvm_test_malloc_attempts_before_fail != -1 )
		{
			vslvm_test_malloc_attempts_before_fail = -1;

			if( test_lv != NULL )
			{
				libvslvm_logical_volume_free(
				 &test_lv,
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
			 "test_lv",
			 test_lv );

			libcerror_error_free(
			 &error );
		}
	}
	/* Test libvslvm_logical_volume_initialize with memset failing
	 */
	vslvm_test_memset_attempts_before_fail = 0;

	result = libvslvm_logical_volume_initialize(
	          &test_lv,
	          io_handle,
	          volume_group,
	          file_io_pool,
	          lv_values,
	          &error );

	if( vslvm_test_memset_attempts_before_fail != -1 )
	{
		vslvm_test_memset_attempts_before_fail = -1;

		if( test_lv != NULL )
		{
			libvslvm_logical_volume_free(
			 &test_lv,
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
#endif /* defined( HAVE_VSLVM_TEST_MEMORY ) */

	/* Test libvslvm_logical_volume_initialize with unsupported stripe count (0) and missing PV
	 */
	result = libvslvm_logical_volume_values_initialize(
	          &bad_lv_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_segment_initialize(
	          &bad_segment,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	( (libvslvm_internal_segment_t *) bad_segment )->offset = 0;
	( (libvslvm_internal_segment_t *) bad_segment )->size   = 4096;

	result = libvslvm_logical_volume_values_append_segment(
	          bad_lv_values,
	          bad_segment,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_logical_volume_initialize(
	          &test_lv,
	          io_handle,
	          volume_group,
	          file_io_pool,
	          bad_lv_values,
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

	result = libvslvm_stripe_initialize(
	          &bad_stripe,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_segment_append_stripe(
	          bad_segment,
	          bad_stripe,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Stripe with unset PV name
	 */
	result = libvslvm_logical_volume_initialize(
	          &test_lv,
	          io_handle,
	          volume_group,
	          file_io_pool,
	          bad_lv_values,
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

	/* Stripe with nonexistent PV name
	 */
	result = libvslvm_internal_stripe_set_physical_volume_name(
	          (libvslvm_internal_stripe_t *) bad_stripe,
	          "pv_missing",
	          11,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_logical_volume_initialize(
	          &test_lv,
	          io_handle,
	          volume_group,
	          file_io_pool,
	          bad_lv_values,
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

	result = libvslvm_logical_volume_values_free(
	          &bad_lv_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test libvslvm_internal_logical_volume_read_buffer_from_file_io_pool error cases
	 */
	read_count = libvslvm_internal_logical_volume_read_buffer_from_file_io_pool(
	              NULL,
	              file_io_pool,
	              read_buffer,
	              64,
	              &error );

	VSLVM_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libvslvm_internal_logical_volume_read_buffer_from_file_io_pool(
	              (libvslvm_internal_logical_volume_t *) logical_volume,
	              NULL,
	              read_buffer,
	              64,
	              &error );

	VSLVM_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libvslvm_internal_logical_volume_read_buffer_from_file_io_pool(
	              (libvslvm_internal_logical_volume_t *) logical_volume,
	              file_io_pool,
	              NULL,
	              64,
	              &error );

	VSLVM_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libvslvm_internal_logical_volume_read_buffer_from_file_io_pool(
	              (libvslvm_internal_logical_volume_t *) logical_volume,
	              file_io_pool,
	              read_buffer,
	              (size_t) SSIZE_MAX + 1,
	              &error );

	VSLVM_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	/* Test libvslvm_internal_logical_volume_seek_offset error case
	 */
	offset = libvslvm_internal_logical_volume_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) -1 );

	libcerror_error_free(
	 &error );

	/* Test getter error propagation when inner values getter fails
	 */
	result = libvslvm_logical_volume_get_name_size(
	          logical_volume,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_logical_volume_get_name(
	          logical_volume,
	          small_string,
	          1,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_logical_volume_get_identifier_size(
	          logical_volume,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_logical_volume_get_identifier(
	          logical_volume,
	          small_string,
	          1,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_logical_volume_get_number_of_segments(
	          logical_volume,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_logical_volume_get_segment(
	          logical_volume,
	          99,
	          &segment,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	(void) string_size;
	(void) number_of_segments;

	/* Test read_buffer and read_buffer_at_offset failure paths with truncated backing pool
	 */
	result = libbfio_pool_initialize(
	          &short_pool,
	          0,
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_initialize(
	          &short_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          short_handle,
	          backing_data,
	          16,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_append_handle(
	          short_pool,
	          &entry_index,
	          short_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	short_handle = NULL;

	result = libvslvm_logical_volume_initialize(
	          &test_lv,
	          io_handle,
	          volume_group,
	          short_pool,
	          lv_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libvslvm_logical_volume_read_buffer(
	              test_lv,
	              read_buffer,
	              64,
	              &error );

	VSLVM_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libvslvm_logical_volume_read_buffer_at_offset(
	              test_lv,
	              read_buffer,
	              64,
	              0,
	              &error );

	VSLVM_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_logical_volume_free(
	          &test_lv,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test libvslvm_logical_volume_read_chunk_data error cases
	 */
	result = libvslvm_logical_volume_read_chunk_data(
	          NULL,
	          file_io_pool,
	          NULL,
	          NULL,
	          0,
	          0,
	          0,
	          64,
	          0,
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_VSLVM_TEST_MEMORY )
	/* Test memcpy failure during logical_volume_read_buffer_from_file_io_pool
	 */
	read_count = libvslvm_logical_volume_read_buffer_at_offset(
	              logical_volume,
	              read_buffer,
	              16,
	              0,
	              &error );

	VSLVM_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	vslvm_test_memcpy_attempts_before_fail = 0;

	read_count = libvslvm_logical_volume_read_buffer_at_offset(
	              logical_volume,
	              read_buffer,
	              16,
	              0,
	              &error );

	if( vslvm_test_memcpy_attempts_before_fail != -1 )
	{
		vslvm_test_memcpy_attempts_before_fail = -1;
	}
	else
	{
		VSLVM_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_VSLVM_TEST_MEMORY ) */

	result = libbfio_pool_free(
	          &short_pool,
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

	libvslvm_logical_volume_values_free(
	 &lv_values,
	 NULL );
	libbfio_pool_free(
	 &file_io_pool,
	 NULL );
	libvslvm_internal_volume_group_free(
	 (libvslvm_internal_volume_group_t **) &volume_group,
	 NULL );
	libvslvm_io_handle_free(
	 &io_handle,
	 NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( test_lv != NULL )
	{
		libvslvm_logical_volume_free(
		 &test_lv,
		 NULL );
	}
	if( logical_volume != NULL )
	{
		libvslvm_logical_volume_free(
		 &logical_volume,
		 NULL );
	}
	if( short_handle != NULL )
	{
		libbfio_handle_free(
		 &short_handle,
		 NULL );
	}
	if( short_pool != NULL )
	{
		libbfio_pool_free(
		 &short_pool,
		 NULL );
	}
	if( bad_lv_values != NULL )
	{
		libvslvm_logical_volume_values_free(
		 &bad_lv_values,
		 NULL );
	}
	if( lv_values != NULL )
	{
		libvslvm_logical_volume_values_free(
		 &lv_values,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( volume_group != NULL )
	{
		libvslvm_internal_volume_group_free(
		 (libvslvm_internal_volume_group_t **) &volume_group,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libvslvm_io_handle_free(
		 &io_handle,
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
	 "libvslvm_logical_volume_initialize",
	 vslvm_test_logical_volume_initialize );

#endif /* defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT ) */

	VSLVM_TEST_RUN(
	 "libvslvm_logical_volume_free",
	 vslvm_test_logical_volume_free );

#if defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT )

	VSLVM_TEST_RUN(
	 "libvslvm_logical_volume_read_seek_and_getters",
	 vslvm_test_logical_volume_read_seek_and_getters );

	VSLVM_TEST_RUN(
	 "libvslvm_logical_volume_error_and_memory_paths",
	 vslvm_test_logical_volume_error_and_memory_paths );

#endif /* defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

