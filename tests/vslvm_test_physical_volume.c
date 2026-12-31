/*
 * Library physical_volume type test program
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
#include "../libvslvm/libvslvm_data_area_descriptor.h"
#include "../libvslvm/libvslvm_physical_volume.h"

#if defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT )

/* Tests the libvslvm_physical_volume_initialize function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_physical_volume_initialize(
     void )
{
	libcerror_error_t *error                    = NULL;
	libvslvm_physical_volume_t *physical_volume = NULL;
	int result                                  = 0;

#if defined( HAVE_VSLVM_TEST_MEMORY )
	int number_of_malloc_fail_tests             = 6;
	int number_of_memset_fail_tests             = 2;
	int test_number                             = 0;
#endif

	/* Test regular cases
	 */
	result = libvslvm_physical_volume_initialize(
	          &physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "physical_volume",
	 physical_volume );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvslvm_internal_physical_volume_free(
	          (libvslvm_internal_physical_volume_t **) &physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "physical_volume",
	 physical_volume );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvslvm_physical_volume_initialize(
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

	physical_volume = (libvslvm_physical_volume_t *) 0x12345678UL;

	result = libvslvm_physical_volume_initialize(
	          &physical_volume,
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

	physical_volume = NULL;

#if defined( HAVE_VSLVM_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libvslvm_physical_volume_initialize with malloc failing
		 */
		vslvm_test_malloc_attempts_before_fail = test_number;

		result = libvslvm_physical_volume_initialize(
		          &physical_volume,
		          &error );

		if( vslvm_test_malloc_attempts_before_fail != -1 )
		{
			vslvm_test_malloc_attempts_before_fail = -1;

			if( physical_volume != NULL )
			{
				libvslvm_internal_physical_volume_free(
				 (libvslvm_internal_physical_volume_t **) &physical_volume,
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
			 "physical_volume",
			 physical_volume );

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
		/* Test libvslvm_physical_volume_initialize with memset failing
		 */
		vslvm_test_memset_attempts_before_fail = test_number;

		result = libvslvm_physical_volume_initialize(
		          &physical_volume,
		          &error );

		if( vslvm_test_memset_attempts_before_fail != -1 )
		{
			vslvm_test_memset_attempts_before_fail = -1;

			if( physical_volume != NULL )
			{
				libvslvm_internal_physical_volume_free(
				 (libvslvm_internal_physical_volume_t **) &physical_volume,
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
			 "physical_volume",
			 physical_volume );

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
	if( physical_volume != NULL )
	{
		libvslvm_internal_physical_volume_free(
		 (libvslvm_internal_physical_volume_t **) &physical_volume,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT ) */

/* Tests the libvslvm_physical_volume_free function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_physical_volume_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvslvm_physical_volume_free(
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

/* Tests the libvslvm_physical_volume_get_name_size function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_physical_volume_get_name_size(
     void )
{
	libcerror_error_t *error                    = NULL;
	libvslvm_physical_volume_t *physical_volume = NULL;
	size_t name_size                            = 0;
	int name_size_is_set                        = 0;
	int result                                  = 0;

	/* Initialize test
	 */
	result = libvslvm_physical_volume_initialize(
	          &physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "physical_volume",
	 physical_volume );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvslvm_physical_volume_get_name_size(
	          physical_volume,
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
	result = libvslvm_physical_volume_get_name_size(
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
		result = libvslvm_physical_volume_get_name_size(
		          physical_volume,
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
	result = libvslvm_internal_physical_volume_free(
	          (libvslvm_internal_physical_volume_t **) &physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "physical_volume",
	 physical_volume );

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
	if( physical_volume != NULL )
	{
		libvslvm_internal_physical_volume_free(
		 (libvslvm_internal_physical_volume_t **) &physical_volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_physical_volume_get_identifier_size function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_physical_volume_get_identifier_size(
     void )
{
	libcerror_error_t *error                    = NULL;
	libvslvm_physical_volume_t *physical_volume = NULL;
	size_t identifier_size                      = 0;
	int identifier_size_is_set                  = 0;
	int result                                  = 0;

	/* Initialize test
	 */
	result = libvslvm_physical_volume_initialize(
	          &physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "physical_volume",
	 physical_volume );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvslvm_physical_volume_get_identifier_size(
	          physical_volume,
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
	result = libvslvm_physical_volume_get_identifier_size(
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
		result = libvslvm_physical_volume_get_identifier_size(
		          physical_volume,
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
	result = libvslvm_internal_physical_volume_free(
	          (libvslvm_internal_physical_volume_t **) &physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "physical_volume",
	 physical_volume );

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
	if( physical_volume != NULL )
	{
		libvslvm_internal_physical_volume_free(
		 (libvslvm_internal_physical_volume_t **) &physical_volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_physical_volume_get_device_path_size function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_physical_volume_get_device_path_size(
     void )
{
	libcerror_error_t *error                    = NULL;
	libvslvm_physical_volume_t *physical_volume = NULL;
	size_t device_path_size                     = 0;
	int device_path_size_is_set                 = 0;
	int result                                  = 0;

	/* Initialize test
	 */
	result = libvslvm_physical_volume_initialize(
	          &physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "physical_volume",
	 physical_volume );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvslvm_physical_volume_get_device_path_size(
	          physical_volume,
	          &device_path_size,
	          &error );

	VSLVM_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	device_path_size_is_set = result;

	/* Test error cases
	 */
	result = libvslvm_physical_volume_get_device_path_size(
	          NULL,
	          &device_path_size,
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

	if( device_path_size_is_set != 0 )
	{
		result = libvslvm_physical_volume_get_device_path_size(
		          physical_volume,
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
	result = libvslvm_internal_physical_volume_free(
	          (libvslvm_internal_physical_volume_t **) &physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "physical_volume",
	 physical_volume );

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
	if( physical_volume != NULL )
	{
		libvslvm_internal_physical_volume_free(
		 (libvslvm_internal_physical_volume_t **) &physical_volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_physical_volume_get_size function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_physical_volume_get_size(
     void )
{
	libcerror_error_t *error                    = NULL;
	libvslvm_physical_volume_t *physical_volume = NULL;
	size64_t size                               = 0;
	int result                                  = 0;
	int size_is_set                             = 0;

	/* Initialize test
	 */
	result = libvslvm_physical_volume_initialize(
	          &physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "physical_volume",
	 physical_volume );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvslvm_physical_volume_get_size(
	          physical_volume,
	          &size,
	          &error );

	VSLVM_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	size_is_set = result;

	/* Test error cases
	 */
	result = libvslvm_physical_volume_get_size(
	          NULL,
	          &size,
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

	if( size_is_set != 0 )
	{
		result = libvslvm_physical_volume_get_size(
		          physical_volume,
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
	result = libvslvm_internal_physical_volume_free(
	          (libvslvm_internal_physical_volume_t **) &physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "physical_volume",
	 physical_volume );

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
	if( physical_volume != NULL )
	{
		libvslvm_internal_physical_volume_free(
		 (libvslvm_internal_physical_volume_t **) &physical_volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_physical_volume_get_number_of_data_area_descriptors function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_physical_volume_get_number_of_data_area_descriptors(
     void )
{
	libcerror_error_t *error                    = NULL;
	libvslvm_physical_volume_t *physical_volume = NULL;
	int number_of_data_area_descriptors         = 0;
	int number_of_data_area_descriptors_is_set  = 0;
	int result                                  = 0;

	/* Initialize test
	 */
	result = libvslvm_physical_volume_initialize(
	          &physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "physical_volume",
	 physical_volume );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvslvm_physical_volume_get_number_of_data_area_descriptors(
	          physical_volume,
	          &number_of_data_area_descriptors,
	          &error );

	VSLVM_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	number_of_data_area_descriptors_is_set = result;

	/* Test error cases
	 */
	result = libvslvm_physical_volume_get_number_of_data_area_descriptors(
	          NULL,
	          &number_of_data_area_descriptors,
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

	if( number_of_data_area_descriptors_is_set != 0 )
	{
		result = libvslvm_physical_volume_get_number_of_data_area_descriptors(
		          physical_volume,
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
	result = libvslvm_internal_physical_volume_free(
	          (libvslvm_internal_physical_volume_t **) &physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "physical_volume",
	 physical_volume );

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
	if( physical_volume != NULL )
	{
		libvslvm_internal_physical_volume_free(
		 (libvslvm_internal_physical_volume_t **) &physical_volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_physical_volume_get_number_of_metadata_area_descriptors function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_physical_volume_get_number_of_metadata_area_descriptors(
     void )
{
	libcerror_error_t *error                       = NULL;
	libvslvm_physical_volume_t *physical_volume    = NULL;
	int number_of_metadata_area_descriptors        = 0;
	int number_of_metadata_area_descriptors_is_set = 0;
	int result                                     = 0;

	/* Initialize test
	 */
	result = libvslvm_physical_volume_initialize(
	          &physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "physical_volume",
	 physical_volume );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvslvm_physical_volume_get_number_of_metadata_area_descriptors(
	          physical_volume,
	          &number_of_metadata_area_descriptors,
	          &error );

	VSLVM_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	number_of_metadata_area_descriptors_is_set = result;

	/* Test error cases
	 */
	result = libvslvm_physical_volume_get_number_of_metadata_area_descriptors(
	          NULL,
	          &number_of_metadata_area_descriptors,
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

	if( number_of_metadata_area_descriptors_is_set != 0 )
	{
		result = libvslvm_physical_volume_get_number_of_metadata_area_descriptors(
		          physical_volume,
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
	result = libvslvm_internal_physical_volume_free(
	          (libvslvm_internal_physical_volume_t **) &physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "physical_volume",
	 physical_volume );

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
	if( physical_volume != NULL )
	{
		libvslvm_internal_physical_volume_free(
		 (libvslvm_internal_physical_volume_t **) &physical_volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_physical_volume_get_name, set_name and compare_by_name functions
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_physical_volume_name_functions(
     void )
{
	char name[ 16 ];

	libcerror_error_t *error                    = NULL;
	libvslvm_physical_volume_t *physical_volume = NULL;
	int result                                  = 0;

	/* Initialize test
	 */
	result = libvslvm_physical_volume_initialize(
	          &physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "physical_volume",
	 physical_volume );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test set_name error cases
	 */
	result = libvslvm_physical_volume_set_name(
	          NULL,
	          "pv0",
	          4,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_physical_volume_set_name(
	          physical_volume,
	          NULL,
	          4,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_physical_volume_set_name(
	          physical_volume,
	          "pv0",
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_physical_volume_set_name(
	          physical_volume,
	          "pv0",
	          (size_t) MEMORY_MAXIMUM_ALLOCATION_SIZE + 1,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test regular set_name (and overwriting an existing name), get_name and compare_by_name
	 */
	result = libvslvm_physical_volume_set_name(
	          physical_volume,
	          "pv1",
	          4,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvslvm_physical_volume_set_name(
	          physical_volume,
	          "pv0",
	          4,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvslvm_physical_volume_get_name(
	          physical_volume,
	          name,
	          16,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = narrow_string_compare(
	          name,
	          "pv0",
	          4 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libvslvm_physical_volume_compare_by_name(
	          physical_volume,
	          "pv0",
	          3,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_physical_volume_compare_by_name(
	          physical_volume,
	          "pv1",
	          3,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libvslvm_physical_volume_compare_by_name(
	          physical_volume,
	          "pv00",
	          4,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test get_name and compare_by_name error cases
	 */
	result = libvslvm_physical_volume_get_name(
	          NULL,
	          name,
	          16,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_physical_volume_get_name(
	          physical_volume,
	          NULL,
	          16,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_physical_volume_get_name(
	          physical_volume,
	          name,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_physical_volume_get_name(
	          physical_volume,
	          name,
	          2,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_physical_volume_compare_by_name(
	          NULL,
	          "pv0",
	          3,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_physical_volume_compare_by_name(
	          physical_volume,
	          NULL,
	          3,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_physical_volume_compare_by_name(
	          physical_volume,
	          "pv0",
	          (size_t) SSIZE_MAX + 1,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libvslvm_internal_physical_volume_free(
	          (libvslvm_internal_physical_volume_t **) &physical_volume,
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
	if( physical_volume != NULL )
	{
		libvslvm_internal_physical_volume_free(
		 (libvslvm_internal_physical_volume_t **) &physical_volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_physical_volume_get_identifier and set_identifier functions
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_physical_volume_identifier_functions(
     void )
{
	char identifier[ 40 ];

	const char *test_identifier                 = "abcdef-1234-5678-9012-3456-7890-123456";
	libcerror_error_t *error                    = NULL;
	libvslvm_physical_volume_t *physical_volume = NULL;
	size_t identifier_size                      = 0;
	int result                                  = 0;

	/* Initialize test
	 */
	result = libvslvm_physical_volume_initialize(
	          &physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test set_identifier error cases
	 */
	result = libvslvm_physical_volume_set_identifier(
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

	result = libvslvm_physical_volume_set_identifier(
	          physical_volume,
	          NULL,
	          39,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_physical_volume_set_identifier(
	          physical_volume,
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
	result = libvslvm_physical_volume_set_identifier(
	          physical_volume,
	          test_identifier,
	          39,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_physical_volume_get_identifier_size(
	          physical_volume,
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

	result = libvslvm_physical_volume_get_identifier(
	          physical_volume,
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
	result = libvslvm_physical_volume_get_identifier(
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

	result = libvslvm_physical_volume_get_identifier(
	          physical_volume,
	          NULL,
	          40,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_physical_volume_get_identifier(
	          physical_volume,
	          identifier,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_physical_volume_get_identifier(
	          physical_volume,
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
	result = libvslvm_internal_physical_volume_free(
	          (libvslvm_internal_physical_volume_t **) &physical_volume,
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
	if( physical_volume != NULL )
	{
		libvslvm_internal_physical_volume_free(
		 (libvslvm_internal_physical_volume_t **) &physical_volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_physical_volume_get_device_path and set_device_path functions
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_physical_volume_device_path_functions(
     void )
{
	char device_path[ 32 ];

	libcerror_error_t *error                    = NULL;
	libvslvm_physical_volume_t *physical_volume = NULL;
	int result                                  = 0;

	/* Initialize test
	 */
	result = libvslvm_physical_volume_initialize(
	          &physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test set_device_path error cases
	 */
	result = libvslvm_physical_volume_set_device_path(
	          NULL,
	          "/dev/sda1",
	          10,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_physical_volume_set_device_path(
	          physical_volume,
	          NULL,
	          10,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_physical_volume_set_device_path(
	          physical_volume,
	          "/dev/sda1",
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_physical_volume_set_device_path(
	          physical_volume,
	          "/dev/sda1",
	          (size_t) MEMORY_MAXIMUM_ALLOCATION_SIZE + 1,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test regular set_device_path (and overwriting) and get_device_path
	 */
	result = libvslvm_physical_volume_set_device_path(
	          physical_volume,
	          "/dev/sdb1",
	          10,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_physical_volume_set_device_path(
	          physical_volume,
	          "/dev/sda1",
	          10,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_physical_volume_get_device_path(
	          physical_volume,
	          device_path,
	          32,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = narrow_string_compare(
	          device_path,
	          "/dev/sda1",
	          10 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test get_device_path error cases
	 */
	result = libvslvm_physical_volume_get_device_path(
	          NULL,
	          device_path,
	          32,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_physical_volume_get_device_path(
	          physical_volume,
	          NULL,
	          32,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_physical_volume_get_device_path(
	          physical_volume,
	          device_path,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_physical_volume_get_device_path(
	          physical_volume,
	          device_path,
	          4,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libvslvm_internal_physical_volume_free(
	          (libvslvm_internal_physical_volume_t **) &physical_volume,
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
	if( physical_volume != NULL )
	{
		libvslvm_internal_physical_volume_free(
		 (libvslvm_internal_physical_volume_t **) &physical_volume,
		 NULL );
	}
	return( 0 );
}

/* Tests label reading and descriptor retrieval functions of libvslvm_physical_volume
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_physical_volume_read_label_and_descriptors(
     void )
{
	uint8_t label_data[ 1024 ];

	libbfio_handle_t *file_io_handle                      = NULL;
	libbfio_pool_t *file_io_pool                          = NULL;
	libcerror_error_t *error                              = NULL;
	libvslvm_data_area_descriptor_t *data_area_descriptor = NULL;
	libvslvm_physical_volume_t *physical_volume           = NULL;
	void *memcpy_result                                   = NULL;
	void *memset_result                                   = NULL;
	off64_t descriptor_offset                             = 0;
	size64_t descriptor_size                              = 0;
	uint32_t checksum                                     = 0;
	int entry_index                                       = 0;
	int number_of_descriptors                             = 0;
	int result                                            = 0;

	/* Initialize test
	 */
	result = libvslvm_physical_volume_initialize(
	          &physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memset_result = memory_set(
	                 label_data,
	                 0,
	                 1024 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Build a valid PV label at offset 512
	 */
	memcpy_result = memory_copy(
	                 &( label_data[ 512 ] ),
	                 "LABELONE",
	                 8 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );
	byte_stream_copy_from_uint64_little_endian(
	 &( label_data[ 520 ] ),
	 (uint64_t) 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( label_data[ 532 ] ),
	 (uint32_t) 32 );

	memcpy_result = memory_copy(
	                 &( label_data[ 536 ] ),
	                 "LVM2 001",
	                 8 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	memcpy_result = memory_copy(
	                 &( label_data[ 544 ] ),
	                 "abcdef12345678901234567890123456",
	                 32 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );
	byte_stream_copy_from_uint64_little_endian(
	 &( label_data[ 576 ] ),
	 (uint64_t) 10485760 );

	/* Data area descriptor 0: offset 1048576, size 4194304
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( label_data[ 584 ] ),
	 (uint64_t) 1048576 );

	byte_stream_copy_from_uint64_little_endian(
	 &( label_data[ 592 ] ),
	 (uint64_t) 4194304 );

	/* Data area descriptor 1: offset 5242880, size 0 (rest of device)
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( label_data[ 600 ] ),
	 (uint64_t) 5242880 );

	byte_stream_copy_from_uint64_little_endian(
	 &( label_data[ 608 ] ),
	 (uint64_t) 0 );

	/* Empty data area descriptor terminator at 616..631 (already 0)
	 * Metadata area descriptor 0 at 632..647: offset 4096, size 1044480
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( label_data[ 632 ] ),
	 (uint64_t) 4096 );

	byte_stream_copy_from_uint64_little_endian(
	 &( label_data[ 640 ] ),
	 (uint64_t) 1044480 );

	result = libvslvm_checksum_calculate_weak_crc32(
	          &checksum,
	          &( label_data[ 532 ] ),
	          512 - 20,
	          0xf597a6cfUL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( label_data[ 528 ] ),
	 checksum );

	/* Test libvslvm_internal_physical_volume_read_label_data regular and non-label cases
	 */
	result = libvslvm_internal_physical_volume_read_label_data(
	          (libvslvm_internal_physical_volume_t *) physical_volume,
	          label_data,
	          512,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libvslvm_internal_physical_volume_read_label_data(
	          (libvslvm_internal_physical_volume_t *) physical_volume,
	          &( label_data[ 512 ] ),
	          512,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Verify parsed data area descriptors
	 */
	result = libvslvm_physical_volume_get_number_of_data_area_descriptors(
	          physical_volume,
	          &number_of_descriptors,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "number_of_descriptors",
	 number_of_descriptors,
	 2 );

	result = libvslvm_physical_volume_get_data_area_descriptor(
	          physical_volume,
	          0,
	          &data_area_descriptor,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "data_area_descriptor",
	 data_area_descriptor );

	result = libvslvm_data_area_descriptor_get(
	          data_area_descriptor,
	          &descriptor_offset,
	          &descriptor_size,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_INT64(
	 "descriptor_offset",
	 descriptor_offset,
	 (off64_t) 1048576 );

	VSLVM_TEST_ASSERT_EQUAL_UINT64(
	 "descriptor_size",
	 descriptor_size,
	 (size64_t) 4194304 );

	data_area_descriptor = NULL;

	/* Test get_data_area_descriptor_by_offset
	 */
	result = libvslvm_physical_volume_get_data_area_descriptor_by_offset(
	          physical_volume,
	          5242880,
	          &data_area_descriptor,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "data_area_descriptor",
	 data_area_descriptor );

	data_area_descriptor = NULL;

	/* Verify parsed metadata area descriptors
	 */
	result = libvslvm_physical_volume_get_number_of_metadata_area_descriptors(
	          physical_volume,
	          &number_of_descriptors,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "number_of_descriptors",
	 number_of_descriptors,
	 1 );

	result = libvslvm_physical_volume_get_metadata_area_descriptor(
	          physical_volume,
	          0,
	          &data_area_descriptor,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "data_area_descriptor",
	 data_area_descriptor );

	data_area_descriptor = NULL;

	/* Test descriptor getter error cases
	 */
	result = libvslvm_physical_volume_get_data_area_descriptor(
	          NULL,
	          0,
	          &data_area_descriptor,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_physical_volume_get_data_area_descriptor(
	          physical_volume,
	          -1,
	          &data_area_descriptor,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_physical_volume_get_data_area_descriptor_by_offset(
	          NULL,
	          0,
	          &data_area_descriptor,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_physical_volume_get_data_area_descriptor_by_offset(
	          physical_volume,
	          0,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_physical_volume_get_metadata_area_descriptor(
	          NULL,
	          0,
	          &data_area_descriptor,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_physical_volume_get_metadata_area_descriptor(
	          physical_volume,
	          -1,
	          &data_area_descriptor,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test read_label_data error cases
	 */
	result = libvslvm_internal_physical_volume_read_label_data(
	          NULL,
	          &( label_data[ 512 ] ),
	          512,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_internal_physical_volume_read_label_data(
	          (libvslvm_internal_physical_volume_t *) physical_volume,
	          NULL,
	          512,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_internal_physical_volume_read_label_data(
	          (libvslvm_internal_physical_volume_t *) physical_volume,
	          &( label_data[ 512 ] ),
	          16,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test checksum mismatch
	 */
	label_data[ 528 ] ^= 0xff;

	result = libvslvm_internal_physical_volume_read_label_data(
	          (libvslvm_internal_physical_volume_t *) physical_volume,
	          &( label_data[ 512 ] ),
	          512,
	          &error );

	label_data[ 528 ] ^= 0xff;

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libvslvm_physical_volume_read_label_file_io_pool
	 */
	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          label_data,
	          1024,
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

	result = libbfio_pool_append_handle(
	          file_io_pool,
	          &entry_index,
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_io_handle = NULL;

	result = libvslvm_physical_volume_read_label_file_io_pool(
	          physical_volume,
	          file_io_pool,
	          entry_index,
	          512,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test read_label_file_io_pool error cases
	 */
	result = libvslvm_physical_volume_read_label_file_io_pool(
	          NULL,
	          file_io_pool,
	          entry_index,
	          512,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_physical_volume_read_label_file_io_pool(
	          physical_volume,
	          NULL,
	          entry_index,
	          512,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_physical_volume_read_label_file_io_pool(
	          physical_volume,
	          file_io_pool,
	          entry_index,
	          1024,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libvslvm_physical_volume_read_element_data error cases
	 */
	result = libvslvm_physical_volume_read_element_data(
	          NULL,
	          file_io_pool,
	          NULL,
	          NULL,
	          entry_index,
	          0,
	          1024,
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
	result = libbfio_pool_free(
	          &file_io_pool,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_internal_physical_volume_free(
	          (libvslvm_internal_physical_volume_t **) &physical_volume,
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
	if( physical_volume != NULL )
	{
		libvslvm_internal_physical_volume_free(
		 (libvslvm_internal_physical_volume_t **) &physical_volume,
		 NULL );
	}
	return( 0 );
}

/* Tests physical volume error paths and memory fault injection
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_physical_volume_error_and_memory_paths(
     void )
{
	uint8_t label_data[ 512 ];

#if defined( HAVE_VSLVM_TEST_MEMORY )
	char string_buffer[ 64 ];
#endif

	libbfio_handle_t *file_io_handle                      = NULL;
	libbfio_pool_t *file_io_pool                          = NULL;
	libcerror_error_t *error                              = NULL;
	libvslvm_data_area_descriptor_t *data_area_descriptor = NULL;
	libvslvm_physical_volume_t *physical_volume           = NULL;
	void *memcpy_result                                   = NULL;
	void *memset_result                                   = NULL;
	uint32_t checksum                                     = 0;
	int entry_index                                       = 0;
	int result                                            = 0;

#if defined( HAVE_VSLVM_TEST_MEMORY )
	int number_of_malloc_fail_tests                       = 10;
	int test_number                                       = 0;
#endif

	/* Test libvslvm_internal_physical_volume_free error case
	 */
	result = libvslvm_internal_physical_volume_free(
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_physical_volume_initialize(
	          &physical_volume,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_data_area_descriptor_by_offset error and not-found cases
	 */
	result = libvslvm_physical_volume_get_data_area_descriptor_by_offset(
	          NULL,
	          0,
	          &data_area_descriptor,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_physical_volume_get_data_area_descriptor_by_offset(
	          physical_volume,
	          0,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_physical_volume_get_data_area_descriptor_by_offset(
	          physical_volume,
	          4096,
	          &data_area_descriptor,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test internal_physical_volume_read_label_data error cases
	 */
	result = libvslvm_internal_physical_volume_read_label_data(
	          NULL,
	          label_data,
	          512,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Build valid PV label with 1 data area and 1 metadata area
	 */
	memset_result = memory_set(
	                 label_data,
	                 0,
	                 512 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memcpy_result = memory_copy(
	                 label_data,
	                 "LABELONE",
	                 8 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );
	byte_stream_copy_from_uint64_little_endian(
	 &( label_data[ 8 ] ),
	 (uint64_t) 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( label_data[ 20 ] ),
	 (uint32_t) 32 );

	memcpy_result = memory_copy(
	                 &( label_data[ 24 ] ),
	                 "LVM2 001",
	                 8 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	memcpy_result = memory_copy(
	                 &( label_data[ 32 ] ),
	                 "abcdef12345678901234567890123456",
	                 32 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );
	byte_stream_copy_from_uint64_little_endian(
	 &( label_data[ 64 ] ),
	 (uint64_t) 65536 );

	byte_stream_copy_from_uint64_little_endian(
	 &( label_data[ 72 ] ),
	 (uint64_t) 8192 );

	byte_stream_copy_from_uint64_little_endian(
	 &( label_data[ 104 ] ),
	 (uint64_t) 4096 );

	byte_stream_copy_from_uint64_little_endian(
	 &( label_data[ 112 ] ),
	 (uint64_t) 4096 );

	result = libvslvm_checksum_calculate_weak_crc32(
	          &checksum,
	          &( label_data[ 20 ] ),
	          512 - 20,
	          0xf597a6cfUL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( label_data[ 16 ] ),
	 checksum );

#if defined( HAVE_VSLVM_TEST_MEMORY )
	/* Test set_name / get_name / set_device_path / get_device_path / set_identifier / get_identifier memory failures
	 */
	vslvm_test_malloc_attempts_before_fail = 0;

	result = libvslvm_physical_volume_set_name(
	          physical_volume,
	          "pv0",
	          3,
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
	vslvm_test_memcpy_attempts_before_fail = 0;

	result = libvslvm_physical_volume_set_name(
	          physical_volume,
	          "pv0",
	          3,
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
	result = libvslvm_physical_volume_set_name(
	          physical_volume,
	          "pv0",
	          3,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	vslvm_test_memcpy_attempts_before_fail = 0;

	result = libvslvm_physical_volume_get_name(
	          physical_volume,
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
	vslvm_test_malloc_attempts_before_fail = 0;

	result = libvslvm_physical_volume_set_device_path(
	          physical_volume,
	          "/dev/sda1",
	          9,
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
	vslvm_test_memcpy_attempts_before_fail = 0;

	result = libvslvm_physical_volume_set_device_path(
	          physical_volume,
	          "/dev/sda1",
	          9,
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
	result = libvslvm_physical_volume_set_device_path(
	          physical_volume,
	          "/dev/sda1",
	          9,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	vslvm_test_memcpy_attempts_before_fail = 0;

	result = libvslvm_physical_volume_get_device_path(
	          physical_volume,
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

	result = libvslvm_physical_volume_set_identifier(
	          physical_volume,
	          "abcdef-1234-5678-9012-3456-7890-123456",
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
	result = libvslvm_physical_volume_set_identifier(
	          physical_volume,
	          "abcdef-1234-5678-9012-3456-7890-123456",
	          39,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	vslvm_test_memcpy_attempts_before_fail = 0;

	result = libvslvm_physical_volume_get_identifier(
	          physical_volume,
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
	/* Test internal_physical_volume_read_label_data with malloc failing
	 */
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		result = libvslvm_internal_physical_volume_free(
		          (libvslvm_internal_physical_volume_t **) &physical_volume,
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

		vslvm_test_malloc_attempts_before_fail = test_number;

		result = libvslvm_internal_physical_volume_read_label_data(
		          (libvslvm_internal_physical_volume_t *) physical_volume,
		          label_data,
		          512,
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

	/* Test libvslvm_physical_volume_read_element_data error cases
	 */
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
	          &file_io_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          label_data,
	          512,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_append_handle(
	          file_io_pool,
	          &entry_index,
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_io_handle = NULL;

	result = libvslvm_physical_volume_read_element_data(
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          0,
	          512,
	          0,
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_physical_volume_read_element_data(
	          NULL,
	          file_io_pool,
	          NULL,
	          NULL,
	          5,
	          0,
	          512,
	          0,
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbfio_pool_free(
	          &file_io_pool,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_internal_physical_volume_free(
	          (libvslvm_internal_physical_volume_t **) &physical_volume,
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
	if( physical_volume != NULL )
	{
		libvslvm_internal_physical_volume_free(
		 (libvslvm_internal_physical_volume_t **) &physical_volume,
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
	 "libvslvm_physical_volume_initialize",
	 vslvm_test_physical_volume_initialize );

#endif /* defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT ) */

	VSLVM_TEST_RUN(
	 "libvslvm_physical_volume_free",
	 vslvm_test_physical_volume_free );

#if defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT )

	VSLVM_TEST_RUN(
	 "libvslvm_physical_volume_get_name_size",
	 vslvm_test_physical_volume_get_name_size );

	VSLVM_TEST_RUN(
	 "libvslvm_physical_volume_name_functions",
	 vslvm_test_physical_volume_name_functions );

	VSLVM_TEST_RUN(
	 "libvslvm_physical_volume_get_identifier_size",
	 vslvm_test_physical_volume_get_identifier_size );

	VSLVM_TEST_RUN(
	 "libvslvm_physical_volume_identifier_functions",
	 vslvm_test_physical_volume_identifier_functions );

	VSLVM_TEST_RUN(
	 "libvslvm_physical_volume_get_device_path_size",
	 vslvm_test_physical_volume_get_device_path_size );

	VSLVM_TEST_RUN(
	 "libvslvm_physical_volume_device_path_functions",
	 vslvm_test_physical_volume_device_path_functions );

	VSLVM_TEST_RUN(
	 "libvslvm_physical_volume_get_size",
	 vslvm_test_physical_volume_get_size );

	VSLVM_TEST_RUN(
	 "libvslvm_physical_volume_get_number_of_data_area_descriptors",
	 vslvm_test_physical_volume_get_number_of_data_area_descriptors );

	VSLVM_TEST_RUN(
	 "libvslvm_physical_volume_get_number_of_metadata_area_descriptors",
	 vslvm_test_physical_volume_get_number_of_metadata_area_descriptors );

	VSLVM_TEST_RUN(
	 "libvslvm_physical_volume_read_label_and_descriptors",
	 vslvm_test_physical_volume_read_label_and_descriptors );

	VSLVM_TEST_RUN(
	 "libvslvm_physical_volume_error_and_memory_paths",
	 vslvm_test_physical_volume_error_and_memory_paths );

#endif /* defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

