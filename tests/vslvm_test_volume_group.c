/*
 * Library volume_group type test program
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

#include "vslvm_test_libcerror.h"
#include "vslvm_test_libvslvm.h"
#include "vslvm_test_macros.h"
#include "vslvm_test_memory.h"
#include "vslvm_test_unused.h"

#include "../libvslvm/libvslvm_io_handle.h"
#include "../libvslvm/libvslvm_logical_volume.h"
#include "../libvslvm/libvslvm_logical_volume_values.h"
#include "../libvslvm/libvslvm_physical_volume.h"
#include "../libvslvm/libvslvm_volume_group.h"

#if defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT )

/* Tests the libvslvm_volume_group_initialize function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_volume_group_initialize(
     void )
{
	libcerror_error_t *error              = NULL;
	libvslvm_volume_group_t *volume_group = NULL;
	int result                            = 0;

#if defined( HAVE_VSLVM_TEST_MEMORY )
	int number_of_malloc_fail_tests       = 6;
	int number_of_memset_fail_tests       = 2;
	int test_number                       = 0;
#endif

	/* Test regular cases
	 */
	result = libvslvm_volume_group_initialize(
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

	result = libvslvm_internal_volume_group_free(
	          (libvslvm_internal_volume_group_t **) &volume_group,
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
	result = libvslvm_volume_group_initialize(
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

	volume_group = (libvslvm_volume_group_t *) 0x12345678UL;

	result = libvslvm_volume_group_initialize(
	          &volume_group,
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

	volume_group = NULL;

#if defined( HAVE_VSLVM_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libvslvm_volume_group_initialize with malloc failing
		 */
		vslvm_test_malloc_attempts_before_fail = test_number;

		result = libvslvm_volume_group_initialize(
		          &volume_group,
		          &error );

		if( vslvm_test_malloc_attempts_before_fail != -1 )
		{
			vslvm_test_malloc_attempts_before_fail = -1;

			if( volume_group != NULL )
			{
				libvslvm_internal_volume_group_free(
				 (libvslvm_internal_volume_group_t **) &volume_group,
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
			 "volume_group",
			 volume_group );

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
		/* Test libvslvm_volume_group_initialize with memset failing
		 */
		vslvm_test_memset_attempts_before_fail = test_number;

		result = libvslvm_volume_group_initialize(
		          &volume_group,
		          &error );

		if( vslvm_test_memset_attempts_before_fail != -1 )
		{
			vslvm_test_memset_attempts_before_fail = -1;

			if( volume_group != NULL )
			{
				libvslvm_internal_volume_group_free(
				 (libvslvm_internal_volume_group_t **) &volume_group,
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
			 "volume_group",
			 volume_group );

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
	if( volume_group != NULL )
	{
		libvslvm_internal_volume_group_free(
		 (libvslvm_internal_volume_group_t **) &volume_group,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT ) */

/* Tests the libvslvm_volume_group_free function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_volume_group_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvslvm_volume_group_free(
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

/* Tests the libvslvm_volume_group_get_name_size function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_volume_group_get_name_size(
     void )
{
	libcerror_error_t *error              = NULL;
	libvslvm_volume_group_t *volume_group = NULL;
	size_t name_size                      = 0;
	int name_size_is_set                  = 0;
	int result                            = 0;

	/* Initialize test
	 */
	result = libvslvm_volume_group_initialize(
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

	/* Test regular cases
	 */
	result = libvslvm_volume_group_get_name_size(
	          volume_group,
	          &name_size,
	          &error );

	VSLVM_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	name_size_is_set = result;

	/* Test error cases
	 */
	result = libvslvm_volume_group_get_name_size(
	          NULL,
	          &name_size,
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

	if( name_size_is_set != 0 )
	{
		result = libvslvm_volume_group_get_name_size(
		          volume_group,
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
	}
	/* Clean up
	 */
	result = libvslvm_internal_volume_group_free(
	          (libvslvm_internal_volume_group_t **) &volume_group,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume_group != NULL )
	{
		libvslvm_internal_volume_group_free(
		 (libvslvm_internal_volume_group_t **) &volume_group,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_volume_group_get_identifier_size function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_volume_group_get_identifier_size(
     void )
{
	libcerror_error_t *error              = NULL;
	libvslvm_volume_group_t *volume_group = NULL;
	size_t identifier_size                = 0;
	int identifier_size_is_set            = 0;
	int result                            = 0;

	/* Initialize test
	 */
	result = libvslvm_volume_group_initialize(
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

	/* Test regular cases
	 */
	result = libvslvm_volume_group_get_identifier_size(
	          volume_group,
	          &identifier_size,
	          &error );

	VSLVM_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	identifier_size_is_set = result;

	/* Test error cases
	 */
	result = libvslvm_volume_group_get_identifier_size(
	          NULL,
	          &identifier_size,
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

	if( identifier_size_is_set != 0 )
	{
		result = libvslvm_volume_group_get_identifier_size(
		          volume_group,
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
	}
	/* Clean up
	 */
	result = libvslvm_internal_volume_group_free(
	          (libvslvm_internal_volume_group_t **) &volume_group,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume_group != NULL )
	{
		libvslvm_internal_volume_group_free(
		 (libvslvm_internal_volume_group_t **) &volume_group,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_volume_group_get_sequence_number function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_volume_group_get_sequence_number(
     void )
{
	libcerror_error_t *error              = NULL;
	libvslvm_volume_group_t *volume_group = NULL;
	uint32_t sequence_number              = 0;
	int result                            = 0;
	int sequence_number_is_set            = 0;

	/* Initialize test
	 */
	result = libvslvm_volume_group_initialize(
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

	/* Test regular cases
	 */
	result = libvslvm_volume_group_get_sequence_number(
	          volume_group,
	          &sequence_number,
	          &error );

	VSLVM_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	sequence_number_is_set = result;

	/* Test error cases
	 */
	result = libvslvm_volume_group_get_sequence_number(
	          NULL,
	          &sequence_number,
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

	if( sequence_number_is_set != 0 )
	{
		result = libvslvm_volume_group_get_sequence_number(
		          volume_group,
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
	}
	/* Clean up
	 */
	result = libvslvm_internal_volume_group_free(
	          (libvslvm_internal_volume_group_t **) &volume_group,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume_group != NULL )
	{
		libvslvm_internal_volume_group_free(
		 (libvslvm_internal_volume_group_t **) &volume_group,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_volume_group_get_extent_size function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_volume_group_get_extent_size(
     void )
{
	libcerror_error_t *error              = NULL;
	libvslvm_volume_group_t *volume_group = NULL;
	size64_t extent_size                  = 0;
	int extent_size_is_set                = 0;
	int result                            = 0;

	/* Initialize test
	 */
	result = libvslvm_volume_group_initialize(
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

	/* Test regular cases
	 */
	result = libvslvm_volume_group_get_extent_size(
	          volume_group,
	          &extent_size,
	          &error );

	VSLVM_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	extent_size_is_set = result;

	/* Test error cases
	 */
	result = libvslvm_volume_group_get_extent_size(
	          NULL,
	          &extent_size,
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

	if( extent_size_is_set != 0 )
	{
		result = libvslvm_volume_group_get_extent_size(
		          volume_group,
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
	}
	/* Clean up
	 */
	result = libvslvm_internal_volume_group_free(
	          (libvslvm_internal_volume_group_t **) &volume_group,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume_group != NULL )
	{
		libvslvm_internal_volume_group_free(
		 (libvslvm_internal_volume_group_t **) &volume_group,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_volume_group_get_number_of_physical_volumes function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_volume_group_get_number_of_physical_volumes(
     void )
{
	libcerror_error_t *error              = NULL;
	libvslvm_volume_group_t *volume_group = NULL;
	int number_of_physical_volumes        = 0;
	int number_of_physical_volumes_is_set = 0;
	int result                            = 0;

	/* Initialize test
	 */
	result = libvslvm_volume_group_initialize(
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

	/* Test regular cases
	 */
	result = libvslvm_volume_group_get_number_of_physical_volumes(
	          volume_group,
	          &number_of_physical_volumes,
	          &error );

	VSLVM_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	number_of_physical_volumes_is_set = result;

	/* Test error cases
	 */
	result = libvslvm_volume_group_get_number_of_physical_volumes(
	          NULL,
	          &number_of_physical_volumes,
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

	if( number_of_physical_volumes_is_set != 0 )
	{
		result = libvslvm_volume_group_get_number_of_physical_volumes(
		          volume_group,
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
	}
	/* Clean up
	 */
	result = libvslvm_internal_volume_group_free(
	          (libvslvm_internal_volume_group_t **) &volume_group,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume_group != NULL )
	{
		libvslvm_internal_volume_group_free(
		 (libvslvm_internal_volume_group_t **) &volume_group,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_volume_group_get_number_of_logical_volumes function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_volume_group_get_number_of_logical_volumes(
     void )
{
	libcerror_error_t *error              = NULL;
	libvslvm_volume_group_t *volume_group = NULL;
	int number_of_logical_volumes         = 0;
	int number_of_logical_volumes_is_set  = 0;
	int result                            = 0;

	/* Initialize test
	 */
	result = libvslvm_volume_group_initialize(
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

	/* Test regular cases
	 */
	result = libvslvm_volume_group_get_number_of_logical_volumes(
	          volume_group,
	          &number_of_logical_volumes,
	          &error );

	VSLVM_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	number_of_logical_volumes_is_set = result;

	/* Test error cases
	 */
	result = libvslvm_volume_group_get_number_of_logical_volumes(
	          NULL,
	          &number_of_logical_volumes,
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

	if( number_of_logical_volumes_is_set != 0 )
	{
		result = libvslvm_volume_group_get_number_of_logical_volumes(
		          volume_group,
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
	}
	/* Clean up
	 */
	result = libvslvm_internal_volume_group_free(
	          (libvslvm_internal_volume_group_t **) &volume_group,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume_group != NULL )
	{
		libvslvm_internal_volume_group_free(
		 (libvslvm_internal_volume_group_t **) &volume_group,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_volume_group_set_io_values function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_volume_group_set_io_values(
     void )
{
	libcerror_error_t *error              = NULL;
	libvslvm_io_handle_t *io_handle       = NULL;
	libvslvm_volume_group_t *volume_group = NULL;
	int result                            = 0;

	/* Initialize test
	 */
	result = libvslvm_volume_group_initialize(
	          &volume_group,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_io_handle_initialize(
	          &io_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libvslvm_volume_group_set_io_values(
	          volume_group,
	          io_handle,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libvslvm_volume_group_set_io_values(
	          NULL,
	          io_handle,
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
	result = libvslvm_internal_volume_group_free(
	          (libvslvm_internal_volume_group_t **) &volume_group,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_io_handle_free(
	          &io_handle,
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

/* Tests the libvslvm_volume_group_get_name and set_name functions
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_volume_group_name_functions(
     void )
{
	char name[ 32 ];

	libcerror_error_t *error              = NULL;
	libvslvm_volume_group_t *volume_group = NULL;
	int result                            = 0;

	/* Initialize test
	 */
	result = libvslvm_volume_group_initialize(
	          &volume_group,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test set_name error cases
	 */
	result = libvslvm_internal_volume_group_set_name(
	          NULL,
	          "vg0",
	          4,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_internal_volume_group_set_name(
	          (libvslvm_internal_volume_group_t *) volume_group,
	          NULL,
	          4,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_internal_volume_group_set_name(
	          (libvslvm_internal_volume_group_t *) volume_group,
	          "vg0",
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_internal_volume_group_set_name(
	          (libvslvm_internal_volume_group_t *) volume_group,
	          "vg0",
	          (size_t) MEMORY_MAXIMUM_ALLOCATION_SIZE + 1,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test regular set_name and get_name
	 */
	result = libvslvm_internal_volume_group_set_name(
	          (libvslvm_internal_volume_group_t *) volume_group,
	          "vg0",
	          4,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test set_name when already set
	 */
	result = libvslvm_internal_volume_group_set_name(
	          (libvslvm_internal_volume_group_t *) volume_group,
	          "vg1",
	          4,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_volume_group_get_name(
	          volume_group,
	          name,
	          32,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = narrow_string_compare(
	          name,
	          "vg0",
	          4 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test get_name error cases
	 */
	result = libvslvm_volume_group_get_name(
	          NULL,
	          name,
	          32,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_volume_group_get_name(
	          volume_group,
	          NULL,
	          32,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_volume_group_get_name(
	          volume_group,
	          name,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_volume_group_get_name(
	          volume_group,
	          name,
	          2,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libvslvm_internal_volume_group_free(
	          (libvslvm_internal_volume_group_t **) &volume_group,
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
	if( volume_group != NULL )
	{
		libvslvm_internal_volume_group_free(
		 (libvslvm_internal_volume_group_t **) &volume_group,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_volume_group_get_identifier and set_identifier functions
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_volume_group_identifier_functions(
     void )
{
	char identifier[ 40 ];

	const char *test_identifier           = "123456-7890-1234-5678-9012-3456-789012";
	libcerror_error_t *error              = NULL;
	libvslvm_volume_group_t *volume_group = NULL;
	size_t identifier_size                = 0;
	int result                            = 0;

	/* Initialize test
	 */
	result = libvslvm_volume_group_initialize(
	          &volume_group,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test set_identifier error cases
	 */
	result = libvslvm_volume_group_set_identifier(
	          NULL,
	          test_identifier,
	          39,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_volume_group_set_identifier(
	          volume_group,
	          NULL,
	          39,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_volume_group_set_identifier(
	          volume_group,
	          test_identifier,
	          10,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test regular set_identifier and get_identifier
	 */
	result = libvslvm_volume_group_set_identifier(
	          volume_group,
	          test_identifier,
	          39,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_volume_group_get_identifier_size(
	          volume_group,
	          &identifier_size,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_SIZE(
	 "identifier_size",
	 identifier_size,
	 (size_t) 39 );

	result = libvslvm_volume_group_get_identifier(
	          volume_group,
	          identifier,
	          40,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = narrow_string_compare(
	          identifier,
	          test_identifier,
	          39 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test get_identifier error cases
	 */
	result = libvslvm_volume_group_get_identifier(
	          NULL,
	          identifier,
	          40,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_volume_group_get_identifier(
	          volume_group,
	          NULL,
	          40,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_volume_group_get_identifier(
	          volume_group,
	          identifier,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_volume_group_get_identifier(
	          volume_group,
	          identifier,
	          10,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libvslvm_internal_volume_group_free(
	          (libvslvm_internal_volume_group_t **) &volume_group,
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
	if( volume_group != NULL )
	{
		libvslvm_internal_volume_group_free(
		 (libvslvm_internal_volume_group_t **) &volume_group,
		 NULL );
	}
	return( 0 );
}

/* Tests physical and logical volume collection functions of libvslvm_volume_group
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_volume_group_volumes_functions(
     void )
{
	libcerror_error_t *error                                = NULL;
	libvslvm_logical_volume_t *logical_volume               = NULL;
	libvslvm_logical_volume_values_t *logical_volume_values = NULL;
	libvslvm_physical_volume_t *get_physical_volume         = NULL;
	libvslvm_physical_volume_t *physical_volume             = NULL;
	libvslvm_volume_group_t *volume_group                   = NULL;
	int result                                              = 0;

	/* Initialize test
	 */
	result = libvslvm_volume_group_initialize(
	          &volume_group,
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

	result = libvslvm_logical_volume_values_initialize(
	          &logical_volume_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test append_physical_volume error cases
	 */
	result = libvslvm_volume_group_append_physical_volume(
	          NULL,
	          physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_volume_group_append_physical_volume(
	          volume_group,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test regular append and get physical volume
	 */
	result = libvslvm_volume_group_append_physical_volume(
	          volume_group,
	          physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	physical_volume = NULL;

	result = libvslvm_volume_group_get_physical_volume(
	          volume_group,
	          0,
	          &get_physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "get_physical_volume",
	 get_physical_volume );

	result = libvslvm_physical_volume_free(
	          &get_physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_volume_group_get_physical_volume_by_name(
	          volume_group,
	          "pv0",
	          3,
	          &get_physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "get_physical_volume",
	 get_physical_volume );

	result = libvslvm_physical_volume_free(
	          &get_physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_volume_group_get_physical_volume_by_name(
	          volume_group,
	          "pv99",
	          4,
	          &get_physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test physical volume get error cases
	 */
	result = libvslvm_volume_group_get_physical_volume(
	          NULL,
	          0,
	          &get_physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_volume_group_get_physical_volume(
	          volume_group,
	          0,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_volume_group_get_physical_volume(
	          volume_group,
	          -1,
	          &get_physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_volume_group_get_physical_volume_by_name(
	          NULL,
	          "pv0",
	          3,
	          &get_physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_volume_group_get_physical_volume_by_name(
	          volume_group,
	          NULL,
	          3,
	          &get_physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_volume_group_get_physical_volume_by_name(
	          volume_group,
	          "pv0",
	          3,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test append_logical_volume and get_logical_volume
	 */
	result = libvslvm_volume_group_append_logical_volume(
	          NULL,
	          logical_volume_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_volume_group_append_logical_volume(
	          volume_group,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_volume_group_append_logical_volume(
	          volume_group,
	          logical_volume_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	logical_volume_values = NULL;

	result = libvslvm_volume_group_get_logical_volume(
	          volume_group,
	          0,
	          &logical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "logical_volume",
	 logical_volume );

	result = libvslvm_logical_volume_free(
	          &logical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_logical_volume error cases
	 */
	result = libvslvm_volume_group_get_logical_volume(
	          NULL,
	          0,
	          &logical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_volume_group_get_logical_volume(
	          volume_group,
	          0,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_volume_group_get_logical_volume(
	          volume_group,
	          -1,
	          &logical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libvslvm_internal_volume_group_free(
	          (libvslvm_internal_volume_group_t **) &volume_group,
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
	if( physical_volume != NULL )
	{
		libvslvm_internal_physical_volume_free(
		 (libvslvm_internal_physical_volume_t **) &physical_volume,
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

/* Tests volume group error paths and memory fault injection
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_volume_group_error_and_memory_paths(
     void )
{
#if defined( HAVE_VSLVM_TEST_MEMORY )
	char string_buffer[ 64 ];
#endif

	libcerror_error_t *error                    = NULL;
	libvslvm_logical_volume_t *logical_volume   = NULL;
	libvslvm_logical_volume_values_t *lv_values = NULL;
	libvslvm_physical_volume_t *physical_volume = NULL;
	libvslvm_volume_group_t *volume_group       = NULL;
	int result                                  = 0;

	/* Test libvslvm_internal_volume_group_free error case
	 */
	result = libvslvm_internal_volume_group_free(
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libvslvm_volume_group_set_io_values error case
	 */
	result = libvslvm_volume_group_set_io_values(
	          NULL,
	          NULL,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_volume_group_initialize(
	          &volume_group,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_physical_volume_by_name error cases
	 */
	result = libvslvm_volume_group_get_physical_volume_by_name(
	          NULL,
	          "pv0",
	          3,
	          &physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	physical_volume = (libvslvm_physical_volume_t *) 0x12345678UL;

	result = libvslvm_volume_group_get_physical_volume_by_name(
	          volume_group,
	          "pv0",
	          3,
	          &physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	physical_volume = NULL;

	result = libvslvm_volume_group_get_physical_volume_by_name(
	          volume_group,
	          "pv0",
	          3,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_VSLVM_TEST_MEMORY )
	/* Test memcpy failure in set_name / get_name / set_identifier / get_identifier
	 */
	vslvm_test_memcpy_attempts_before_fail = 0;

	result = libvslvm_internal_volume_group_set_name(
	          (libvslvm_internal_volume_group_t *) volume_group,
	          "testvg",
	          6,
	          &error );

	if( vslvm_test_memcpy_attempts_before_fail != -1 )
	{
		vslvm_test_memcpy_attempts_before_fail = -1;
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
	result = libvslvm_internal_volume_group_set_name(
	          (libvslvm_internal_volume_group_t *) volume_group,
	          "testvg",
	          6,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	vslvm_test_memcpy_attempts_before_fail = 0;

	result = libvslvm_volume_group_get_name(
	          volume_group,
	          string_buffer,
	          64,
	          &error );

	if( vslvm_test_memcpy_attempts_before_fail != -1 )
	{
		vslvm_test_memcpy_attempts_before_fail = -1;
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
	vslvm_test_memcpy_attempts_before_fail = 0;

	result = libvslvm_volume_group_set_identifier(
	          volume_group,
	          "123456-1234-1234-1234-1234-1234-123456",
	          39,
	          &error );

	if( vslvm_test_memcpy_attempts_before_fail != -1 )
	{
		vslvm_test_memcpy_attempts_before_fail = -1;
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
	result = libvslvm_volume_group_set_identifier(
	          volume_group,
	          "123456-1234-1234-1234-1234-1234-123456",
	          39,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	vslvm_test_memcpy_attempts_before_fail = 0;

	result = libvslvm_volume_group_get_identifier(
	          volume_group,
	          string_buffer,
	          64,
	          &error );

	if( vslvm_test_memcpy_attempts_before_fail != -1 )
	{
		vslvm_test_memcpy_attempts_before_fail = -1;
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
	/* Test append_physical_volume / append_logical_volume with malloc failing
	 */
	result = libvslvm_physical_volume_initialize(
	          &physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	vslvm_test_realloc_attempts_before_fail = 0;

	result = libvslvm_volume_group_append_physical_volume(
	          volume_group,
	          physical_volume,
	          &error );

	if( vslvm_test_realloc_attempts_before_fail != -1 )
	{
		vslvm_test_realloc_attempts_before_fail = -1;
		physical_volume                         = NULL;
	}
	else
	{
		VSLVM_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		libvslvm_internal_physical_volume_free(
		 (libvslvm_internal_physical_volume_t **) &physical_volume,
		 NULL );
	}
	result = libvslvm_logical_volume_values_initialize(
	          &lv_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	vslvm_test_realloc_attempts_before_fail = 0;

	result = libvslvm_volume_group_append_logical_volume(
	          volume_group,
	          lv_values,
	          &error );

	if( vslvm_test_realloc_attempts_before_fail != -1 )
	{
		vslvm_test_realloc_attempts_before_fail = -1;
		lv_values                               = NULL;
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
	if( lv_values != NULL )
	{
		result = libvslvm_volume_group_append_logical_volume(
		          volume_group,
		          lv_values,
		          &error );

		VSLVM_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		lv_values = NULL;
	}
	/* Test get_logical_volume error cases
	 */
	logical_volume = (libvslvm_logical_volume_t *) 0x12345678UL;

	result = libvslvm_volume_group_get_logical_volume(
	          volume_group,
	          0,
	          &logical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	logical_volume = NULL;

	vslvm_test_malloc_attempts_before_fail = 0;

	result = libvslvm_volume_group_get_logical_volume(
	          volume_group,
	          0,
	          &logical_volume,
	          &error );

	if( vslvm_test_malloc_attempts_before_fail != -1 )
	{
		vslvm_test_malloc_attempts_before_fail = -1;

		if( logical_volume != NULL )
		{
			libvslvm_logical_volume_free(
			 &logical_volume,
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

	result = libvslvm_internal_volume_group_free(
	          (libvslvm_internal_volume_group_t **) &volume_group,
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
	if( logical_volume != NULL )
	{
		libvslvm_logical_volume_free(
		 &logical_volume,
		 NULL );
	}
	if( lv_values != NULL )
	{
		libvslvm_logical_volume_values_free(
		 &lv_values,
		 NULL );
	}
	if( physical_volume != NULL )
	{
		libvslvm_internal_physical_volume_free(
		 (libvslvm_internal_physical_volume_t **) &physical_volume,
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
	 "libvslvm_volume_group_initialize",
	 vslvm_test_volume_group_initialize );

#endif /* defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT ) */

	VSLVM_TEST_RUN(
	 "libvslvm_volume_group_free",
	 vslvm_test_volume_group_free );

#if defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT )

	VSLVM_TEST_RUN(
	 "libvslvm_volume_group_set_io_values",
	 vslvm_test_volume_group_set_io_values );

	VSLVM_TEST_RUN(
	 "libvslvm_volume_group_get_name_size",
	 vslvm_test_volume_group_get_name_size );

	VSLVM_TEST_RUN(
	 "libvslvm_volume_group_name_functions",
	 vslvm_test_volume_group_name_functions );

	VSLVM_TEST_RUN(
	 "libvslvm_volume_group_get_identifier_size",
	 vslvm_test_volume_group_get_identifier_size );

	VSLVM_TEST_RUN(
	 "libvslvm_volume_group_identifier_functions",
	 vslvm_test_volume_group_identifier_functions );

	VSLVM_TEST_RUN(
	 "libvslvm_volume_group_get_sequence_number",
	 vslvm_test_volume_group_get_sequence_number );

	VSLVM_TEST_RUN(
	 "libvslvm_volume_group_get_extent_size",
	 vslvm_test_volume_group_get_extent_size );

	VSLVM_TEST_RUN(
	 "libvslvm_volume_group_get_number_of_physical_volumes",
	 vslvm_test_volume_group_get_number_of_physical_volumes );

	VSLVM_TEST_RUN(
	 "libvslvm_volume_group_get_number_of_logical_volumes",
	 vslvm_test_volume_group_get_number_of_logical_volumes );

	VSLVM_TEST_RUN(
	 "libvslvm_volume_group_volumes_functions",
	 vslvm_test_volume_group_volumes_functions );

	VSLVM_TEST_RUN(
	 "libvslvm_volume_group_error_and_memory_paths",
	 vslvm_test_volume_group_error_and_memory_paths );

#endif /* defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

