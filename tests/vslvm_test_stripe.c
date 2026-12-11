/*
 * Library stripe type test program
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

#include "../libvslvm/libvslvm_stripe.h"

#if defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT )

/* Tests the libvslvm_stripe_initialize function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_stripe_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libvslvm_stripe_t *stripe       = NULL;
	int result                      = 0;

#if defined( HAVE_VSLVM_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libvslvm_stripe_initialize(
	          &stripe,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "stripe",
	 stripe );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvslvm_internal_stripe_free(
	          (libvslvm_internal_stripe_t **) &stripe,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "stripe",
	 stripe );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvslvm_stripe_initialize(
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

	stripe = (libvslvm_stripe_t *) 0x12345678UL;

	result = libvslvm_stripe_initialize(
	          &stripe,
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

	stripe = NULL;

#if defined( HAVE_VSLVM_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libvslvm_stripe_initialize with malloc failing
		 */
		vslvm_test_malloc_attempts_before_fail = test_number;

		result = libvslvm_stripe_initialize(
		          &stripe,
		          &error );

		if( vslvm_test_malloc_attempts_before_fail != -1 )
		{
			vslvm_test_malloc_attempts_before_fail = -1;

			if( stripe != NULL )
			{
				libvslvm_internal_stripe_free(
				 (libvslvm_internal_stripe_t **) &stripe,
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
			 "stripe",
			 stripe );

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
		/* Test libvslvm_stripe_initialize with memset failing
		 */
		vslvm_test_memset_attempts_before_fail = test_number;

		result = libvslvm_stripe_initialize(
		          &stripe,
		          &error );

		if( vslvm_test_memset_attempts_before_fail != -1 )
		{
			vslvm_test_memset_attempts_before_fail = -1;

			if( stripe != NULL )
			{
				libvslvm_internal_stripe_free(
				 (libvslvm_internal_stripe_t **) &stripe,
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
			 "stripe",
			 stripe );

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
	if( stripe != NULL )
	{
		libvslvm_internal_stripe_free(
		 (libvslvm_internal_stripe_t **) &stripe,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT ) */

/* Tests the libvslvm_stripe_free function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_stripe_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvslvm_stripe_free(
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

#if defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT )
	result = libvslvm_internal_stripe_free(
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
#endif /* defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT ) */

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

/* Tests the libvslvm_stripe_get_physical_volume_name_size function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_stripe_get_physical_volume_name_size(
     void )
{
	libcerror_error_t *error             = NULL;
	libvslvm_stripe_t *stripe            = NULL;
	size_t physical_volume_name_size     = 0;
	int physical_volume_name_size_is_set = 0;
	int result                           = 0;

	/* Initialize test
	 */
	result = libvslvm_stripe_initialize(
	          &stripe,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "stripe",
	 stripe );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvslvm_stripe_get_physical_volume_name_size(
	          stripe,
	          &physical_volume_name_size,
	          &error );

	VSLVM_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	physical_volume_name_size_is_set = result;

	/* Test error cases
	 */
	result = libvslvm_stripe_get_physical_volume_name_size(
	          NULL,
	          &physical_volume_name_size,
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

	if( physical_volume_name_size_is_set != 0 )
	{
		result = libvslvm_stripe_get_physical_volume_name_size(
		          stripe,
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
	result = libvslvm_internal_stripe_free(
	          (libvslvm_internal_stripe_t **) &stripe,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "stripe",
	 stripe );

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
	if( stripe != NULL )
	{
		libvslvm_internal_stripe_free(
		 (libvslvm_internal_stripe_t **) &stripe,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_stripe_get_data_area_offset function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_stripe_get_data_area_offset(
     void )
{
	libcerror_error_t *error    = NULL;
	libvslvm_stripe_t *stripe   = NULL;
	off64_t data_area_offset    = 0;
	int data_area_offset_is_set = 0;
	int result                  = 0;

	/* Initialize test
	 */
	result = libvslvm_stripe_initialize(
	          &stripe,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "stripe",
	 stripe );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvslvm_stripe_get_data_area_offset(
	          stripe,
	          &data_area_offset,
	          &error );

	VSLVM_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	data_area_offset_is_set = result;

	/* Test error cases
	 */
	result = libvslvm_stripe_get_data_area_offset(
	          NULL,
	          &data_area_offset,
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

	if( data_area_offset_is_set != 0 )
	{
		result = libvslvm_stripe_get_data_area_offset(
		          stripe,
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
	result = libvslvm_internal_stripe_free(
	          (libvslvm_internal_stripe_t **) &stripe,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "stripe",
	 stripe );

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
	if( stripe != NULL )
	{
		libvslvm_internal_stripe_free(
		 (libvslvm_internal_stripe_t **) &stripe,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_stripe_get_physical_volume_name function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_stripe_get_physical_volume_name(
     void )
{
	char physical_volume_name[ 16 ];

	libcerror_error_t *error  = NULL;
	libvslvm_stripe_t *stripe = NULL;
	int result                = 0;

	/* Initialize test
	 */
	result = libvslvm_stripe_initialize(
	          &stripe,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "stripe",
	 stripe );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvslvm_internal_stripe_set_physical_volume_name(
	          (libvslvm_internal_stripe_t *) stripe,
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

	/* Test regular cases
	 */
	result = libvslvm_stripe_get_physical_volume_name(
	          stripe,
	          physical_volume_name,
	          16,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          physical_volume_name,
	          "pv0",
	          4 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libvslvm_stripe_get_physical_volume_name(
	          NULL,
	          physical_volume_name,
	          16,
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

	result = libvslvm_stripe_get_physical_volume_name(
	          stripe,
	          NULL,
	          16,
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

	result = libvslvm_stripe_get_physical_volume_name(
	          stripe,
	          physical_volume_name,
	          (size_t) SSIZE_MAX + 1,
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

	result = libvslvm_stripe_get_physical_volume_name(
	          stripe,
	          physical_volume_name,
	          2,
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

#if defined( HAVE_VSLVM_TEST_MEMORY )

	/* Test libvslvm_stripe_get_physical_volume_name with memcpy failing
	 */
	vslvm_test_memcpy_attempts_before_fail = 0;

	result = libvslvm_stripe_get_physical_volume_name(
	          stripe,
	          physical_volume_name,
	          16,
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

		VSLVM_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_VSLVM_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libvslvm_internal_stripe_free(
	          (libvslvm_internal_stripe_t **) &stripe,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "stripe",
	 stripe );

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
	if( stripe != NULL )
	{
		libvslvm_internal_stripe_free(
		 (libvslvm_internal_stripe_t **) &stripe,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_internal_stripe_set_physical_volume_name function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_stripe_set_physical_volume_name(
     void )
{
	libcerror_error_t *error  = NULL;
	libvslvm_stripe_t *stripe = NULL;
	int result                = 0;

	/* Initialize test
	 */
	result = libvslvm_stripe_initialize(
	          &stripe,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "stripe",
	 stripe );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases before setting
	 */
	result = libvslvm_internal_stripe_set_physical_volume_name(
	          NULL,
	          "pv0",
	          4,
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

	result = libvslvm_internal_stripe_set_physical_volume_name(
	          (libvslvm_internal_stripe_t *) stripe,
	          NULL,
	          4,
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

	result = libvslvm_internal_stripe_set_physical_volume_name(
	          (libvslvm_internal_stripe_t *) stripe,
	          "pv0",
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

	result = libvslvm_internal_stripe_set_physical_volume_name(
	          (libvslvm_internal_stripe_t *) stripe,
	          "pv0",
	          (size_t) MEMORY_MAXIMUM_ALLOCATION_SIZE + 1,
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

#if defined( HAVE_VSLVM_TEST_MEMORY )

	/* Test libvslvm_internal_stripe_set_physical_volume_name with malloc failing
	 */
	vslvm_test_malloc_attempts_before_fail = 0;

	result = libvslvm_internal_stripe_set_physical_volume_name(
	          (libvslvm_internal_stripe_t *) stripe,
	          "pv0",
	          4,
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

		VSLVM_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libvslvm_internal_stripe_set_physical_volume_name with memcpy failing
	 */
	vslvm_test_memcpy_attempts_before_fail = 0;

	result = libvslvm_internal_stripe_set_physical_volume_name(
	          (libvslvm_internal_stripe_t *) stripe,
	          "pv0",
	          4,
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

		VSLVM_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_VSLVM_TEST_MEMORY ) */

	/* Test regular cases
	 */
	result = libvslvm_internal_stripe_set_physical_volume_name(
	          (libvslvm_internal_stripe_t *) stripe,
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

	/* Test setting when already set
	 */
	result = libvslvm_internal_stripe_set_physical_volume_name(
	          (libvslvm_internal_stripe_t *) stripe,
	          "pv1",
	          4,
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
	result = libvslvm_internal_stripe_free(
	          (libvslvm_internal_stripe_t **) &stripe,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "stripe",
	 stripe );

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
	if( stripe != NULL )
	{
		libvslvm_internal_stripe_free(
		 (libvslvm_internal_stripe_t **) &stripe,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_stripe_set_data_area_offset function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_stripe_set_data_area_offset(
     void )
{
	libcerror_error_t *error  = NULL;
	libvslvm_stripe_t *stripe = NULL;
	off64_t data_area_offset  = 0;
	int result                = 0;

	/* Initialize test
	 */
	result = libvslvm_stripe_initialize(
	          &stripe,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "stripe",
	 stripe );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvslvm_stripe_set_data_area_offset(
	          stripe,
	          4096,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvslvm_stripe_get_data_area_offset(
	          stripe,
	          &data_area_offset,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_INT64(
	 "data_area_offset",
	 data_area_offset,
	 (off64_t) 4096 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvslvm_stripe_set_data_area_offset(
	          NULL,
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

	/* Clean up
	 */
	result = libvslvm_internal_stripe_free(
	          (libvslvm_internal_stripe_t **) &stripe,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "stripe",
	 stripe );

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
	if( stripe != NULL )
	{
		libvslvm_internal_stripe_free(
		 (libvslvm_internal_stripe_t **) &stripe,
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
	 "libvslvm_stripe_initialize",
	 vslvm_test_stripe_initialize );

#endif /* defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT ) */

	VSLVM_TEST_RUN(
	 "libvslvm_stripe_free",
	 vslvm_test_stripe_free );

#if defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT )

	VSLVM_TEST_RUN(
	 "libvslvm_stripe_get_physical_volume_name_size",
	 vslvm_test_stripe_get_physical_volume_name_size );

	VSLVM_TEST_RUN(
	 "libvslvm_stripe_get_physical_volume_name",
	 vslvm_test_stripe_get_physical_volume_name );

	VSLVM_TEST_RUN(
	 "libvslvm_internal_stripe_set_physical_volume_name",
	 vslvm_test_stripe_set_physical_volume_name );

	VSLVM_TEST_RUN(
	 "libvslvm_stripe_get_data_area_offset",
	 vslvm_test_stripe_get_data_area_offset );

	VSLVM_TEST_RUN(
	 "libvslvm_stripe_set_data_area_offset",
	 vslvm_test_stripe_set_data_area_offset );

#endif /* defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

