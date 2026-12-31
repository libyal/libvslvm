/*
 * Library logical_volume_values type test program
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

#include "../libvslvm/libvslvm_logical_volume_values.h"
#include "../libvslvm/libvslvm_segment.h"

#if defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT )

/* Tests the libvslvm_logical_volume_values_initialize function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_logical_volume_values_initialize(
     void )
{
	libcerror_error_t *error                                = NULL;
	libvslvm_logical_volume_values_t *logical_volume_values = NULL;
	int result                                              = 0;

#if defined( HAVE_VSLVM_TEST_MEMORY )
	int number_of_malloc_fail_tests                         = 4;
	int number_of_memset_fail_tests                         = 2;
	int test_number                                         = 0;
#endif

	/* Test regular cases
	 */
	result = libvslvm_logical_volume_values_initialize(
	          &logical_volume_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "logical_volume_values",
	 logical_volume_values );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvslvm_logical_volume_values_free(
	          &logical_volume_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "logical_volume_values",
	 logical_volume_values );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvslvm_logical_volume_values_initialize(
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

	logical_volume_values = (libvslvm_logical_volume_values_t *) 0x12345678UL;

	result = libvslvm_logical_volume_values_initialize(
	          &logical_volume_values,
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

	logical_volume_values = NULL;

#if defined( HAVE_VSLVM_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libvslvm_logical_volume_values_initialize with malloc failing
		 */
		vslvm_test_malloc_attempts_before_fail = test_number;

		result = libvslvm_logical_volume_values_initialize(
		          &logical_volume_values,
		          &error );

		if( vslvm_test_malloc_attempts_before_fail != -1 )
		{
			vslvm_test_malloc_attempts_before_fail = -1;

			if( logical_volume_values != NULL )
			{
				libvslvm_logical_volume_values_free(
				 &logical_volume_values,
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
			 "logical_volume_values",
			 logical_volume_values );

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
		/* Test libvslvm_logical_volume_values_initialize with memset failing
		 */
		vslvm_test_memset_attempts_before_fail = test_number;

		result = libvslvm_logical_volume_values_initialize(
		          &logical_volume_values,
		          &error );

		if( vslvm_test_memset_attempts_before_fail != -1 )
		{
			vslvm_test_memset_attempts_before_fail = -1;

			if( logical_volume_values != NULL )
			{
				libvslvm_logical_volume_values_free(
				 &logical_volume_values,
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
			 "logical_volume_values",
			 logical_volume_values );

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
	if( logical_volume_values != NULL )
	{
		libvslvm_logical_volume_values_free(
		 &logical_volume_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_logical_volume_values_free function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_logical_volume_values_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvslvm_logical_volume_values_free(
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

/* Tests the libvslvm_logical_volume_values_get_name_size function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_logical_volume_values_get_name_size(
     void )
{
	libcerror_error_t *error                                = NULL;
	libvslvm_logical_volume_values_t *logical_volume_values = NULL;
	size_t name_size                                        = 0;
	int name_size_is_set                                    = 0;
	int result                                              = 0;

	/* Initialize test
	 */
	result = libvslvm_logical_volume_values_initialize(
	          &logical_volume_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "logical_volume_values",
	 logical_volume_values );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvslvm_logical_volume_values_get_name_size(
	          logical_volume_values,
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
	result = libvslvm_logical_volume_values_get_name_size(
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
		result = libvslvm_logical_volume_values_get_name_size(
		          logical_volume_values,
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
	result = libvslvm_logical_volume_values_free(
	          &logical_volume_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "logical_volume_values",
	 logical_volume_values );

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
	if( logical_volume_values != NULL )
	{
		libvslvm_logical_volume_values_free(
		 &logical_volume_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_logical_volume_values_get_identifier_size function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_logical_volume_values_get_identifier_size(
     void )
{
	libcerror_error_t *error                                = NULL;
	libvslvm_logical_volume_values_t *logical_volume_values = NULL;
	size_t identifier_size                                  = 0;
	int identifier_size_is_set                              = 0;
	int result                                              = 0;

	/* Initialize test
	 */
	result = libvslvm_logical_volume_values_initialize(
	          &logical_volume_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "logical_volume_values",
	 logical_volume_values );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvslvm_logical_volume_values_get_identifier_size(
	          logical_volume_values,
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
	result = libvslvm_logical_volume_values_get_identifier_size(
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
		result = libvslvm_logical_volume_values_get_identifier_size(
		          logical_volume_values,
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
	result = libvslvm_logical_volume_values_free(
	          &logical_volume_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "logical_volume_values",
	 logical_volume_values );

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
	if( logical_volume_values != NULL )
	{
		libvslvm_logical_volume_values_free(
		 &logical_volume_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_logical_volume_values_get_number_of_segments function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_logical_volume_values_get_number_of_segments(
     void )
{
	libcerror_error_t *error                                = NULL;
	libvslvm_logical_volume_values_t *logical_volume_values = NULL;
	int number_of_segments                                  = 0;
	int number_of_segments_is_set                           = 0;
	int result                                              = 0;

	/* Initialize test
	 */
	result = libvslvm_logical_volume_values_initialize(
	          &logical_volume_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "logical_volume_values",
	 logical_volume_values );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvslvm_logical_volume_values_get_number_of_segments(
	          logical_volume_values,
	          &number_of_segments,
	          &error );

	VSLVM_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	number_of_segments_is_set = result;

	/* Test error cases
	 */
	result = libvslvm_logical_volume_values_get_number_of_segments(
	          NULL,
	          &number_of_segments,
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

	if( number_of_segments_is_set != 0 )
	{
		result = libvslvm_logical_volume_values_get_number_of_segments(
		          logical_volume_values,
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
	result = libvslvm_logical_volume_values_free(
	          &logical_volume_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "logical_volume_values",
	 logical_volume_values );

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
	if( logical_volume_values != NULL )
	{
		libvslvm_logical_volume_values_free(
		 &logical_volume_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_logical_volume_values_get_name and set_name functions
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_logical_volume_values_get_and_set_name(
     void )
{
	char name[ 16 ];

	libcerror_error_t *error                                = NULL;
	libvslvm_logical_volume_values_t *logical_volume_values = NULL;
	int result                                              = 0;

	/* Initialize test
	 */
	result = libvslvm_logical_volume_values_initialize(
	          &logical_volume_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "logical_volume_values",
	 logical_volume_values );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test set error cases
	 */
	result = libvslvm_logical_volume_values_set_name(
	          NULL,
	          "lv0",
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

	result = libvslvm_logical_volume_values_set_name(
	          logical_volume_values,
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

	result = libvslvm_logical_volume_values_set_name(
	          logical_volume_values,
	          "lv0",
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

	result = libvslvm_logical_volume_values_set_name(
	          logical_volume_values,
	          "lv0",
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

	vslvm_test_malloc_attempts_before_fail = 0;

	result = libvslvm_logical_volume_values_set_name(
	          logical_volume_values,
	          "lv0",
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
	vslvm_test_memcpy_attempts_before_fail = 0;

	result = libvslvm_logical_volume_values_set_name(
	          logical_volume_values,
	          "lv0",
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

	/* Test regular set and get cases
	 */
	result = libvslvm_logical_volume_values_set_name(
	          logical_volume_values,
	          "lv0",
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
	result = libvslvm_logical_volume_values_set_name(
	          logical_volume_values,
	          "lv1",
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

	result = libvslvm_logical_volume_values_get_name(
	          logical_volume_values,
	          name,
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
	          name,
	          "lv0",
	          4 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test get error cases
	 */
	result = libvslvm_logical_volume_values_get_name(
	          NULL,
	          name,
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

	result = libvslvm_logical_volume_values_get_name(
	          logical_volume_values,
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

	result = libvslvm_logical_volume_values_get_name(
	          logical_volume_values,
	          name,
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

	result = libvslvm_logical_volume_values_get_name(
	          logical_volume_values,
	          name,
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
	vslvm_test_memcpy_attempts_before_fail = 0;

	result = libvslvm_logical_volume_values_get_name(
	          logical_volume_values,
	          name,
	          32,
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
#endif /* defined( HAVE_VSLVM_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libvslvm_logical_volume_values_free(
	          &logical_volume_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "logical_volume_values",
	 logical_volume_values );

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
	if( logical_volume_values != NULL )
	{
		libvslvm_logical_volume_values_free(
		 &logical_volume_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_logical_volume_values_get_identifier and set_identifier functions
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_logical_volume_values_get_and_set_identifier(
     void )
{
	char identifier[ 40 ];

	const char *test_identifier                             = "123456-7890-1234-5678-9012-3456-789012";
	libcerror_error_t *error                                = NULL;
	libvslvm_logical_volume_values_t *logical_volume_values = NULL;
	size_t identifier_size                                  = 0;
	int result                                              = 0;

	/* Initialize test
	 */
	result = libvslvm_logical_volume_values_initialize(
	          &logical_volume_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "logical_volume_values",
	 logical_volume_values );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test set error cases
	 */
	result = libvslvm_logical_volume_values_set_identifier(
	          NULL,
	          test_identifier,
	          39,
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

	result = libvslvm_logical_volume_values_set_identifier(
	          logical_volume_values,
	          NULL,
	          39,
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

	result = libvslvm_logical_volume_values_set_identifier(
	          logical_volume_values,
	          test_identifier,
	          10,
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

	/* Test regular set and get cases
	 */
	result = libvslvm_logical_volume_values_set_identifier(
	          logical_volume_values,
	          test_identifier,
	          39,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvslvm_logical_volume_values_get_identifier_size(
	          logical_volume_values,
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

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvslvm_logical_volume_values_get_identifier(
	          logical_volume_values,
	          identifier,
	          40,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          identifier,
	          test_identifier,
	          39 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test get error cases
	 */
	result = libvslvm_logical_volume_values_get_identifier(
	          NULL,
	          identifier,
	          40,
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

	result = libvslvm_logical_volume_values_get_identifier(
	          logical_volume_values,
	          NULL,
	          40,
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

	result = libvslvm_logical_volume_values_get_identifier(
	          logical_volume_values,
	          identifier,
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

	result = libvslvm_logical_volume_values_get_identifier(
	          logical_volume_values,
	          identifier,
	          10,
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
	vslvm_test_memcpy_attempts_before_fail = 0;

	result = libvslvm_logical_volume_values_get_identifier(
	          logical_volume_values,
	          identifier,
	          40,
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

	result = libvslvm_logical_volume_values_set_identifier(
	          logical_volume_values,
	          "fedcba-4321-8765-2109-6543-0987-654321",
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
#endif /* defined( HAVE_VSLVM_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libvslvm_logical_volume_values_free(
	          &logical_volume_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "logical_volume_values",
	 logical_volume_values );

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
	if( logical_volume_values != NULL )
	{
		libvslvm_logical_volume_values_free(
		 &logical_volume_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_logical_volume_values_get_segment and append_segment functions
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_logical_volume_values_get_and_append_segment(
     void )
{
	libcerror_error_t *error                                = NULL;
	libvslvm_logical_volume_values_t *logical_volume_values = NULL;
	libvslvm_segment_t *get_segment                         = NULL;
	libvslvm_segment_t *segment                             = NULL;
	int result                                              = 0;

	/* Initialize test
	 */
	result = libvslvm_logical_volume_values_initialize(
	          &logical_volume_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "logical_volume_values",
	 logical_volume_values );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvslvm_segment_initialize(
	          &segment,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "segment",
	 segment );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test append error cases
	 */
	result = libvslvm_logical_volume_values_append_segment(
	          NULL,
	          segment,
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

	result = libvslvm_logical_volume_values_append_segment(
	          logical_volume_values,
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

	/* Test regular append and get cases
	 */
	result = libvslvm_logical_volume_values_append_segment(
	          logical_volume_values,
	          segment,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	segment = NULL;

	result = libvslvm_logical_volume_values_get_segment(
	          logical_volume_values,
	          0,
	          &get_segment,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "get_segment",
	 get_segment );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvslvm_segment_free(
	          &get_segment,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "get_segment",
	 get_segment );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test get error cases
	 */
	result = libvslvm_logical_volume_values_get_segment(
	          NULL,
	          0,
	          &get_segment,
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

	result = libvslvm_logical_volume_values_get_segment(
	          logical_volume_values,
	          0,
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

	get_segment = (libvslvm_segment_t *) 0x12345678UL;

	result = libvslvm_logical_volume_values_get_segment(
	          logical_volume_values,
	          0,
	          &get_segment,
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

	get_segment = NULL;

	result = libvslvm_logical_volume_values_get_segment(
	          logical_volume_values,
	          -1,
	          &get_segment,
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
	result = libvslvm_segment_initialize(
	          &segment,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	vslvm_test_realloc_attempts_before_fail = 0;

	result = libvslvm_logical_volume_values_append_segment(
	          logical_volume_values,
	          segment,
	          &error );

	if( vslvm_test_realloc_attempts_before_fail != -1 )
	{
		vslvm_test_realloc_attempts_before_fail = -1;
		segment                                 = NULL;
	}
	else
	{
		VSLVM_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		libvslvm_internal_segment_free(
		 (libvslvm_internal_segment_t **) &segment,
		 NULL );
	}
#endif /* defined( HAVE_VSLVM_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libvslvm_logical_volume_values_free(
	          &logical_volume_values,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "logical_volume_values",
	 logical_volume_values );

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
	 "libvslvm_logical_volume_values_initialize",
	 vslvm_test_logical_volume_values_initialize );

	VSLVM_TEST_RUN(
	 "libvslvm_logical_volume_values_free",
	 vslvm_test_logical_volume_values_free );

	VSLVM_TEST_RUN(
	 "libvslvm_logical_volume_values_get_name_size",
	 vslvm_test_logical_volume_values_get_name_size );

	VSLVM_TEST_RUN(
	 "libvslvm_logical_volume_values_get_and_set_name",
	 vslvm_test_logical_volume_values_get_and_set_name );

	VSLVM_TEST_RUN(
	 "libvslvm_logical_volume_values_get_identifier_size",
	 vslvm_test_logical_volume_values_get_identifier_size );

	VSLVM_TEST_RUN(
	 "libvslvm_logical_volume_values_get_and_set_identifier",
	 vslvm_test_logical_volume_values_get_and_set_identifier );

	VSLVM_TEST_RUN(
	 "libvslvm_logical_volume_values_get_number_of_segments",
	 vslvm_test_logical_volume_values_get_number_of_segments );

	VSLVM_TEST_RUN(
	 "libvslvm_logical_volume_values_get_and_append_segment",
	 vslvm_test_logical_volume_values_get_and_append_segment );

#endif /* defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );
#endif
}

