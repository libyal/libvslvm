/*
 * Library handle type test program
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

#include "vslvm_test_functions.h"
#include "vslvm_test_getopt.h"
#include "vslvm_test_libbfio.h"
#include "vslvm_test_libcerror.h"
#include "vslvm_test_libclocale.h"
#include "vslvm_test_libuna.h"
#include "vslvm_test_libvslvm.h"
#include "vslvm_test_macros.h"
#include "vslvm_test_memory.h"

#if defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT )
#include "../libvslvm/libvslvm_checksum.h"
#include "../libvslvm/libvslvm_handle.h"
#include "../libvslvm/libvslvm_metadata.h"
#endif

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make vslvm_test_handle generate verbose output
#define VSLVM_TEST_HANDLE_VERBOSE
 */

/* Retrieves source as a narrow string
 * Returns 1 if successful or -1 on error
 */
int vslvm_test_handle_get_narrow_source(
     const system_character_t *source,
     char *narrow_string,
     size_t narrow_string_size,
     libcerror_error_t **error )
{
	static char *function     = "vslvm_test_handle_get_narrow_source";
	size_t narrow_source_size = 0;
	size_t source_length      = 0;

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	int result                = 0;
#endif

	if( source == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid source.",
		 function );

		return( -1 );
	}
	if( narrow_string == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid narrow string.",
		 function );

		return( -1 );
	}
	if( narrow_string_size > (size_t) SSIZE_MAX )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_EXCEEDS_MAXIMUM,
		 "%s: invalid narrow string size value exceeds maximum.",
		 function );

		return( -1 );
	}
	source_length = system_string_length(
	                 source );

	if( source_length > (size_t) ( SSIZE_MAX - 1 ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS,
		 "%s: invalid source length value out of bounds.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf8_string_size_from_utf32(
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          &narrow_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf8_string_size_from_utf16(
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          &narrow_source_size,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_byte_stream_size_from_utf32(
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &narrow_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_byte_stream_size_from_utf16(
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &narrow_source_size,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to determine narrow string size.",
		 function );

		return( -1 );
	}
#else
	narrow_source_size = source_length + 1;

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	if( narrow_string_size < narrow_source_size )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL,
		 "%s: narrow string too small.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf8_string_copy_from_utf32(
		          (libuna_utf8_character_t *) narrow_string,
		          narrow_string_size,
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf8_string_copy_from_utf16(
		          (libuna_utf8_character_t *) narrow_string,
		          narrow_string_size,
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_byte_stream_copy_from_utf32(
		          (uint8_t *) narrow_string,
		          narrow_string_size,
		          libclocale_codepage,
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_byte_stream_copy_from_utf16(
		          (uint8_t *) narrow_string,
		          narrow_string_size,
		          libclocale_codepage,
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to set narrow string.",
		 function );

		return( -1 );
	}
#else
	if( system_string_copy(
	     narrow_string,
	     source,
	     source_length ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_COPY_FAILED,
		 "%s: unable to set narrow string.",
		 function );

		return( -1 );
	}
	narrow_string[ source_length ] = 0;

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	return( 1 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Retrieves source as a wide string
 * Returns 1 if successful or -1 on error
 */
int vslvm_test_handle_get_wide_source(
     const system_character_t *source,
     wchar_t *wide_string,
     size_t wide_string_size,
     libcerror_error_t **error )
{
	static char *function   = "vslvm_test_handle_get_wide_source";
	size_t source_length    = 0;
	size_t wide_source_size = 0;

#if !defined( HAVE_WIDE_SYSTEM_CHARACTER )
	int result              = 0;
#endif

	if( source == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid source.",
		 function );

		return( -1 );
	}
	if( wide_string == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid wide string.",
		 function );

		return( -1 );
	}
	if( wide_string_size > (size_t) SSIZE_MAX )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_EXCEEDS_MAXIMUM,
		 "%s: invalid wide string size value exceeds maximum.",
		 function );

		return( -1 );
	}
	source_length = system_string_length(
	                 source );

	if( source_length > (size_t) ( SSIZE_MAX - 1 ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS,
		 "%s: invalid source length value out of bounds.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	wide_source_size = source_length + 1;
#else
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_size_from_utf8(
		          (libuna_utf8_character_t *) source,
		          source_length + 1,
		          &wide_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_size_from_utf8(
		          (libuna_utf8_character_t *) source,
		          source_length + 1,
		          &wide_source_size,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_size_from_byte_stream(
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &wide_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_size_from_byte_stream(
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &wide_source_size,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to determine wide string size.",
		 function );

		return( -1 );
	}

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	if( wide_string_size < wide_source_size )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL,
		 "%s: wide string too small.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( system_string_copy(
	     wide_string,
	     source,
	     source_length ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_COPY_FAILED,
		 "%s: unable to set wide string.",
		 function );

		return( -1 );
	}
	wide_string[ source_length ] = 0;
#else
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_copy_from_utf8(
		          (libuna_utf32_character_t *) wide_string,
		          wide_string_size,
		          (libuna_utf8_character_t *) source,
		          source_length + 1,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_copy_from_utf8(
		          (libuna_utf16_character_t *) wide_string,
		          wide_string_size,
		          (libuna_utf8_character_t *) source,
		          source_length + 1,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_copy_from_byte_stream(
		          (libuna_utf32_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_copy_from_byte_stream(
		          (libuna_utf16_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to set wide string.",
		 function );

		return( -1 );
	}

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	return( 1 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Creates and opens a source handle
 * Returns 1 if successful or -1 on error
 */
int vslvm_test_handle_open_source(
     libvslvm_handle_t **handle,
     const system_character_t *source,
     libcerror_error_t **error )
{
	static char *function = "vslvm_test_handle_open_source";
	int result            = 0;

	if( handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid handle.",
		 function );

		return( -1 );
	}
	if( source == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid source.",
		 function );

		return( -1 );
	}
	if( libvslvm_handle_initialize(
	     handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize handle.",
		 function );

		goto on_error;
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libvslvm_handle_open_wide(
	          *handle,
	          source,
	          LIBVSLVM_OPEN_READ,
	          error );
#else
	result = libvslvm_handle_open(
	          *handle,
	          source,
	          LIBVSLVM_OPEN_READ,
	          error );
#endif
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open handle.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *handle != NULL )
	{
		libvslvm_handle_free(
		 handle,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source handle
 * Returns 1 if successful or -1 on error
 */
int vslvm_test_handle_close_source(
     libvslvm_handle_t **handle,
     libcerror_error_t **error )
{
	static char *function = "vslvm_test_handle_close_source";
	int result            = 0;

	if( handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid handle.",
		 function );

		return( -1 );
	}
	if( libvslvm_handle_close(
	     *handle,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close handle.",
		 function );

		result = -1;
	}
	if( libvslvm_handle_free(
	     handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free handle.",
		 function );

		result = -1;
	}
	return( result );
}

/* Tests the libvslvm_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_handle_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libvslvm_handle_t *handle       = NULL;
	int result                      = 0;

#if defined( HAVE_VSLVM_TEST_MEMORY )
	int number_of_malloc_fail_tests = 4;
	int number_of_memset_fail_tests = 2;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libvslvm_handle_initialize(
	          &handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvslvm_handle_free(
	          &handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvslvm_handle_initialize(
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

	handle = (libvslvm_handle_t *) 0x12345678UL;

	result = libvslvm_handle_initialize(
	          &handle,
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

	handle = NULL;

#if defined( HAVE_VSLVM_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libvslvm_handle_initialize with malloc failing
		 */
		vslvm_test_malloc_attempts_before_fail = test_number;

		result = libvslvm_handle_initialize(
		          &handle,
		          &error );

		if( vslvm_test_malloc_attempts_before_fail != -1 )
		{
			vslvm_test_malloc_attempts_before_fail = -1;

			if( handle != NULL )
			{
				libvslvm_handle_free(
				 &handle,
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
			 "handle",
			 handle );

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
		/* Test libvslvm_handle_initialize with memset failing
		 */
		vslvm_test_memset_attempts_before_fail = test_number;

		result = libvslvm_handle_initialize(
		          &handle,
		          &error );

		if( vslvm_test_memset_attempts_before_fail != -1 )
		{
			vslvm_test_memset_attempts_before_fail = -1;

			if( handle != NULL )
			{
				libvslvm_handle_free(
				 &handle,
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
			 "handle",
			 handle );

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
	if( handle != NULL )
	{
		libvslvm_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_handle_free function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvslvm_handle_free(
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

/* Tests the libvslvm_handle_open function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_handle_open(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error  = NULL;
	libvslvm_handle_t *handle = NULL;
	int result                = 0;

	/* Initialize test
	 */
	result = vslvm_test_handle_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvslvm_handle_initialize(
	          &handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libvslvm_handle_open(
	          handle,
	          narrow_source,
	          LIBVSLVM_OPEN_READ,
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
	result = libvslvm_handle_open(
	          handle,
	          narrow_source,
	          LIBVSLVM_OPEN_READ,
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
	result = libvslvm_handle_free(
	          &handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libvslvm_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libvslvm_handle_open_wide function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_handle_open_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error  = NULL;
	libvslvm_handle_t *handle = NULL;
	int result                = 0;

	/* Initialize test
	 */
	result = vslvm_test_handle_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvslvm_handle_initialize(
	          &handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libvslvm_handle_open_wide(
	          handle,
	          wide_source,
	          LIBVSLVM_OPEN_READ,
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
	result = libvslvm_handle_open_wide(
	          handle,
	          wide_source,
	          LIBVSLVM_OPEN_READ,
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
	result = libvslvm_handle_free(
	          &handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libvslvm_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libvslvm_handle_close function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_handle_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvslvm_handle_close(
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

/* Tests the libvslvm_handle_open and libvslvm_handle_close functions
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_handle_open_close(
     const system_character_t *source )
{
	libcerror_error_t *error  = NULL;
	libvslvm_handle_t *handle = NULL;
	int result                = 0;

	/* Initialize test
	 */
	result = libvslvm_handle_initialize(
	          &handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libvslvm_handle_open_wide(
	          handle,
	          source,
	          LIBVSLVM_OPEN_READ,
	          &error );
#else
	result = libvslvm_handle_open(
	          handle,
	          source,
	          LIBVSLVM_OPEN_READ,
	          &error );
#endif

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvslvm_handle_close(
	          handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close a second time to validate clean up on close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libvslvm_handle_open_wide(
	          handle,
	          source,
	          LIBVSLVM_OPEN_READ,
	          &error );
#else
	result = libvslvm_handle_open(
	          handle,
	          source,
	          LIBVSLVM_OPEN_READ,
	          &error );
#endif

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvslvm_handle_close(
	          handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libvslvm_handle_free(
	          &handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libvslvm_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvslvm_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_handle_signal_abort(
     libvslvm_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvslvm_handle_signal_abort(
	          handle,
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
	result = libvslvm_handle_signal_abort(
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

/* Tests the libvslvm_handle_get_volume_group function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_handle_get_volume_group(
     libvslvm_handle_t *handle )
{
	libcerror_error_t *error              = NULL;
	libvslvm_volume_group_t *volume_group = 0;
	int result                            = 0;
	int volume_group_is_set               = 0;

	/* Test regular cases
	 */
	result = libvslvm_handle_get_volume_group(
	          handle,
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
	result = libvslvm_handle_get_volume_group(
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
		result = libvslvm_handle_get_volume_group(
		          handle,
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
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT )

/* Tests handle open/read/pool/close/get_volume_group using an in-memory LVM2 image
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_handle_open_file_io_handle_memory(
     void )
{
	uint8_t image_data[ 16384 ];

	const char *metadata_text =
		"test_vg {\n"
		"id = \"123456-7890-1234-5678-9012-3456-789012\"\n"
		"seqno = 1\n"
		"format = \"lvm2\"\n"
		"status = [\"RESIZEABLE\", \"READ\", \"WRITE\"]\n"
		"flags = []\n"
		"extent_size = 16\n"
		"max_lv = 0\n"
		"max_pv = 0\n"
		"metadata_copies = 0\n"
		"physical_volumes {\n"
		"pv0 {\n"
		"id = \"abcdef-1234-5678-9012-3456-7890-123456\"\n"
		"device = \"/dev/sda1\"\n"
		"status = [\"ALLOCATABLE\"]\n"
		"flags = []\n"
		"dev_size = 32\n"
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

	char * const test_filenames[ 1 ]        = { "nonexistent_pv_file.raw" };
	libbfio_handle_t *file_io_handle        = NULL;
	libbfio_pool_t *file_io_pool            = NULL;
	libcerror_error_t *error                = NULL;
	libvslvm_handle_t *handle               = NULL;
	libvslvm_logical_volume_t *logical_vol  = NULL;
	libvslvm_volume_group_t *volume_group   = NULL;
	void *memcpy_result                     = NULL;
	void *memset_result                     = NULL;
	size_t metadata_size                    = 0;
	uint32_t mda_checksum                   = 0;
	uint32_t metadata_checksum              = 0;
	uint32_t pv_checksum                    = 0;
	int entry_index                         = 0;
	int result                              = 0;

	memset_result = memory_set(
	                 image_data,
	                 0,
	                 16384 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Construct PV label at offset 512
	 */
	memcpy_result = memory_copy(
	                 &( image_data[ 512 ] ),
	                 "LABELONE",
	                 8 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );
	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 520 ] ),
	 (uint64_t) 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 532 ] ),
	 (uint32_t) 32 );

	memcpy_result = memory_copy(
	                 &( image_data[ 536 ] ),
	                 "LVM2 001",
	                 8 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	memcpy_result = memory_copy(
	                 &( image_data[ 544 ] ),
	                 "abcdef12345678901234567890123456",
	                 32 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );
	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 576 ] ),
	 (uint64_t) 16384 );

	/* Data area descriptor: offset 8192, size 0 (rest of volume)
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 584 ] ),
	 (uint64_t) 8192 );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 592 ] ),
	 (uint64_t) 0 );

	/* Empty data area terminator at 600..615; metadata area descriptor at 616..631
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 616 ] ),
	 (uint64_t) 4096 );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 624 ] ),
	 (uint64_t) 4096 );

	result = libvslvm_checksum_calculate_weak_crc32(
	          &pv_checksum,
	          &( image_data[ 532 ] ),
	          512 - 20,
	          0xf597a6cfUL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 528 ] ),
	 pv_checksum );

	/* Copy ASCII metadata at offset 4608 (4096 + 512)
	 */
	metadata_size = narrow_string_length(
	                 metadata_text );

	memcpy_result = memory_copy(
	                 &( image_data[ 4608 ] ),
	                 metadata_text,
	                 metadata_size );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );
	result = libvslvm_checksum_calculate_weak_crc32(
	          &metadata_checksum,
	          &( image_data[ 4608 ] ),
	          metadata_size,
	          0xf597a6cfUL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Construct metadata area header at offset 4096
	 */
	memcpy_result = memory_copy(
	                 &( image_data[ 4100 ] ),
	                 "\x20LVM2\x20x[5A%r0N*>",
	                 16 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 4116 ] ),
	 (uint32_t) 1 );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 4120 ] ),
	 (uint64_t) 4096 );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 4128 ] ),
	 (uint64_t) 4096 );

	/* Raw location descriptor 0: offset 512, size metadata_size, checksum metadata_checksum, flags 0
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 4136 ] ),
	 (uint64_t) 512 );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 4144 ] ),
	 (uint64_t) metadata_size );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 4152 ] ),
	 metadata_checksum );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 4156 ] ),
	 (uint32_t) 0 );

	result = libvslvm_checksum_calculate_weak_crc32(
	          &mda_checksum,
	          &( image_data[ 4100 ] ),
	          508,
	          0xf597a6cfUL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 4096 ] ),
	 mda_checksum );

	/* Initialize BFIO memory range and pool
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
	          image_data,
	          16384,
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

	result = libvslvm_handle_initialize(
	          &handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test open_file_io_handle error cases
	 */
	result = libvslvm_handle_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBVSLVM_OPEN_READ,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_handle_open_file_io_handle(
	          handle,
	          NULL,
	          LIBVSLVM_OPEN_READ,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBVSLVM_OPEN_WRITE,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test regular open_file_io_handle
	 */
	result = libvslvm_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBVSLVM_OPEN_READ,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test opening again while already open
	 */
	result = libvslvm_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBVSLVM_OPEN_READ,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Attach file_io_handle to pool and open PV files via pool
	 */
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

	/* Test open_physical_volume_files_file_io_pool error cases
	 */
	result = libvslvm_handle_open_physical_volume_files_file_io_pool(
	          NULL,
	          file_io_pool,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_handle_open_physical_volume_files_file_io_pool(
	          handle,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test open_physical_volume_files error cases
	 */
	result = libvslvm_handle_open_physical_volume_files(
	          NULL,
	          test_filenames,
	          1,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_handle_open_physical_volume_files(
	          handle,
	          NULL,
	          1,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_handle_open_physical_volume_files(
	          handle,
	          test_filenames,
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test regular open_physical_volume_files_file_io_pool
	 */
	result = libvslvm_handle_open_physical_volume_files_file_io_pool(
	          handle,
	          file_io_pool,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_volume_group and logical volume retrieval
	 */
	result = libvslvm_handle_get_volume_group(
	          handle,
	          &volume_group,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "volume_group",
	 volume_group );

	result = libvslvm_volume_group_get_logical_volume(
	          volume_group,
	          0,
	          &logical_vol,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "logical_vol",
	 logical_vol );

	result = libvslvm_logical_volume_free(
	          &logical_vol,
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

	/* Test signal_abort and close
	 */
	result = libvslvm_handle_signal_abort(
	          handle,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( logical_vol != NULL )
	{
		libvslvm_logical_volume_free(
		 &logical_vol,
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
	return( 0 );
}

/* Tests libvslvm_handle_open, libvslvm_handle_open_physical_volume_files,
 * libvslvm_internal_handle_open_physical_volume_file, and
 * libvslvm_internal_handle_open_physical_volume_file_io_handle using a temporary file
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_handle_open_file_and_physical_volumes(
     void )
{
	uint8_t read_buffer[ 16 ];

	const char *metadata_text =
	    "vg0 {\n"
	    "\tid = \"123456-7890-1234-5678-9012-3456-789012\"\n"
	    "\tseqno = 1\n"
	    "\tformat = \"lvm2\"\n"
	    "\tstatus = [\"RESIZEABLE\", \"READ\", \"WRITE\"]\n"
	    "\textent_size = 128\n"
	    "\tmax_lv = 0\n"
	    "\tmax_pv = 0\n"
	    "\tphysical_volumes {\n"
	    "\t\tpv0 {\n"
	    "\t\t\tid = \"abcdef-1234-5678-9012-3456-7890-123456\"\n"
	    "\t\t\tdevice = \"/dev/sda1\"\n"
	    "\t\t\tstatus = [\"ALLOCATABLE\"]\n"
	    "\t\t\tdev_size = 144\n"
	    "\t\t\tpe_start = 16\n"
	    "\t\t\tpe_count = 1\n"
	    "\t\t}\n"
	    "\t}\n"
	    "\tlogical_volumes {\n"
	    "\t\tlv0 {\n"
	    "\t\t\tid = \"fedcba-4321-8765-2109-6543-0987-654321\"\n"
	    "\t\t\tstatus = [\"READ\", \"WRITE\", \"VISIBLE\"]\n"
	    "\t\t\tsegment_count = 1\n"
	    "\t\t\tsegment1 {\n"
	    "\t\t\t\tstart_extent = 0\n"
	    "\t\t\t\textent_count = 1\n"
	    "\t\t\t\ttype = \"striped\"\n"
	    "\t\t\t\tstripe_count = 1\n"
	    "\t\t\t\tstripes = [\n"
	    "\t\t\t\t\t\"pv0\", 0\n"
	    "\t\t\t\t]\n"
	    "\t\t\t}\n"
	    "\t\t}\n"
	    "\t}\n"
	    "}\n";

	char *filenames[ 1 ];
	char filename_buffer[ 32 ] = "vslvm_test_handle.tmp";

	FILE *stream                           = NULL;
	libbfio_handle_t *file_io_handle       = NULL;
	libbfio_pool_t *file_io_pool           = NULL;
	libcerror_error_t *error               = NULL;
	libvslvm_handle_t *handle              = NULL;
	libvslvm_logical_volume_t *logical_vol = NULL;
	libvslvm_volume_group_t *volume_group  = NULL;
	uint8_t *image_data                    = NULL;
	void *memcpy_result                    = NULL;
	void *memset_result                    = NULL;
	size_t image_data_size                 = 73728;
	size_t metadata_size                   = 0;
	size_t write_count                     = 0;
	ssize_t read_count                     = 0;
	uint32_t mda_checksum                  = 0;
	uint32_t metadata_checksum             = 0;
	uint32_t pv_checksum                   = 0;
	int result                             = 0;

	filenames[ 0 ] = filename_buffer;

	image_data = (uint8_t *) memory_allocate(
	                          image_data_size );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "image_data",
	 image_data );

	memset_result = memory_set(
	                 image_data,
	                 0,
	                 image_data_size );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Construct PV label at offset 512 (sector 1)
	 */
	memcpy_result = memory_copy(
	                 &( image_data[ 512 ] ),
	                 "LABELONE",
	                 8 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );
	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 520 ] ),
	 (uint64_t) 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 532 ] ),
	 (uint32_t) 32 );

	memcpy_result = memory_copy(
	                 &( image_data[ 536 ] ),
	                 "LVM2 001",
	                 8 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	memcpy_result = memory_copy(
	                 &( image_data[ 544 ] ),
	                 "abcdef12345678901234567890123456",
	                 32 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );
	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 576 ] ),
	 (uint64_t) image_data_size );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 584 ] ),
	 (uint64_t) 8192 );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 592 ] ),
	 (uint64_t) 0 );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 616 ] ),
	 (uint64_t) 4096 );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 624 ] ),
	 (uint64_t) 4096 );

	result = libvslvm_checksum_calculate_weak_crc32(
	          &pv_checksum,
	          &( image_data[ 532 ] ),
	          512 - 20,
	          0xf597a6cfUL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 528 ] ),
	 pv_checksum );

	/* Copy ASCII metadata at offset 4608 (4096 + 512)
	 */
	metadata_size = narrow_string_length(
	                 metadata_text );

	memcpy_result = memory_copy(
	                 &( image_data[ 4608 ] ),
	                 metadata_text,
	                 metadata_size );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );
	result = libvslvm_checksum_calculate_weak_crc32(
	          &metadata_checksum,
	          &( image_data[ 4608 ] ),
	          metadata_size,
	          0xf597a6cfUL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Construct metadata area header at offset 4096
	 */
	memcpy_result = memory_copy(
	                 &( image_data[ 4100 ] ),
	                 "\x20LVM2\x20x[5A%r0N*>",
	                 16 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );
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

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 4156 ] ),
	 (uint32_t) 0 );

	result = libvslvm_checksum_calculate_weak_crc32(
	          &mda_checksum,
	          &( image_data[ 4100 ] ),
	          508,
	          0xf597a6cfUL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 4096 ] ),
	 mda_checksum );

	/* Place known payload at LV start (data area offset 8192)
	 */
	memcpy_result = memory_copy(
	                 &( image_data[ 8192 ] ),
	                 "LVM2TESTPAYLOAD!",
	                 16 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );
	/* Write temporary LVM2 image file
	 */
	stream = file_stream_open(
	          filename_buffer,
	          FILE_STREAM_BINARY_OPEN_WRITE );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	write_count = file_stream_write(
	               stream,
	               image_data,
	               image_data_size );

	VSLVM_TEST_ASSERT_EQUAL_SIZE(
	 "write_count",
	 write_count,
	 image_data_size );

	result = file_stream_close(
	          stream );
	stream = NULL;

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libvslvm_handle_initialize(
	          &handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test libvslvm_handle_open error cases
	 */
	result = libvslvm_handle_open(
	          NULL,
	          filename_buffer,
	          LIBVSLVM_OPEN_READ,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_handle_open(
	          handle,
	          NULL,
	          LIBVSLVM_OPEN_READ,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_handle_open(
	          handle,
	          filename_buffer,
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_handle_open(
	          handle,
	          filename_buffer,
	          LIBVSLVM_OPEN_WRITE,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_handle_open(
	          handle,
	          "vslvm_test_nonexistent_file.tmp",
	          LIBVSLVM_OPEN_READ,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libvslvm_handle_close when not open
	 */
	result = libvslvm_handle_close(
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_handle_close(
	          handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test regular libvslvm_handle_open
	 */
	result = libvslvm_handle_open(
	          handle,
	          filename_buffer,
	          LIBVSLVM_OPEN_READ,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test opening again while already open
	 */
	result = libvslvm_handle_open(
	          handle,
	          filename_buffer,
	          LIBVSLVM_OPEN_READ,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libvslvm_handle_open_physical_volume_files
	 */
	result = libvslvm_handle_open_physical_volume_files(
	          handle,
	          filenames,
	          1,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test opening physical volume files again while already set
	 */
	result = libvslvm_handle_open_physical_volume_files(
	          handle,
	          filenames,
	          1,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Read logical volume payload end-to-end through opened handle
	 */
	result = libvslvm_handle_get_volume_group(
	          handle,
	          &volume_group,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "volume_group",
	 volume_group );

	result = libvslvm_volume_group_get_logical_volume(
	          volume_group,
	          0,
	          &logical_vol,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "logical_vol",
	 logical_vol );

	read_count = libvslvm_logical_volume_read_buffer(
	              logical_vol,
	              read_buffer,
	              16,
	              &error );

	VSLVM_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	result = memory_compare(
	          read_buffer,
	          "LVM2TESTPAYLOAD!",
	          16 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libvslvm_logical_volume_free(
	          &logical_vol,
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

	/* Test libvslvm_internal_handle_open_physical_volume_file error cases
	 */
	result = libbfio_pool_initialize(
	          &file_io_pool,
	          1,
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_internal_handle_open_physical_volume_file(
	          NULL,
	          file_io_pool,
	          0,
	          filename_buffer,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_internal_handle_open_physical_volume_file(
	          (libvslvm_internal_handle_t *) handle,
	          file_io_pool,
	          0,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_internal_handle_open_physical_volume_file(
	          (libvslvm_internal_handle_t *) handle,
	          file_io_pool,
	          0,
	          "vslvm_test_nonexistent_file.tmp",
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libvslvm_internal_handle_open_physical_volume_file_io_handle error cases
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
	          image_data,
	          16384,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_internal_handle_open_physical_volume_file_io_handle(
	          NULL,
	          file_io_pool,
	          0,
	          file_io_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_internal_handle_open_physical_volume_file_io_handle(
	          (libvslvm_internal_handle_t *) handle,
	          file_io_pool,
	          0,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbfio_handle_free(
	          &file_io_handle,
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

	/* Close and free handle
	 */
	result = libvslvm_handle_close(
	          handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvslvm_handle_free(
	          &handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 filename_buffer );

	memory_free(
	 image_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( logical_vol != NULL )
	{
		libvslvm_logical_volume_free(
		 &logical_vol,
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
	remove(
	 filename_buffer );

	return( 0 );
}

/* Helper to build a synthetic LVM2 image in memory
 * Returns 1 if successful or -1 on error
 */
static int vslvm_test_handle_build_synthetic_image(
     uint8_t *image_data,
     size_t image_data_size,
     int num_data_areas,
     int num_metadata_areas,
     int num_raw_locations,
     const char *metadata_text,
     libcerror_error_t **error )
{
	size_t metadata_size       = 0;
	uint32_t mda_checksum      = 0;
	uint32_t metadata_checksum = 0;
	uint32_t pv_checksum       = 0;

	if( memory_set(
	     image_data,
	     0,
	     image_data_size ) == NULL )
	{
		return( -1 );
	}
	/* PV label at offset 512 (sector 1)
	 */
	if( memory_copy(
	     &( image_data[ 512 ] ),
	     "LABELONE",
	     8 ) == NULL )
	{
		return( -1 );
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
		return( -1 );
	}
	if( memory_copy(
	     &( image_data[ 544 ] ),
	     "abcdef12345678901234567890123456",
	     32 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 576 ] ),
	 (uint64_t) image_data_size );

	/* Data area descriptors start at offset 584 (16 bytes each), terminated by 0,0
	 */
	if( num_data_areas >= 1 )
	{
		byte_stream_copy_from_uint64_little_endian(
		 &( image_data[ 584 ] ),
		 (uint64_t) 8192 );

		byte_stream_copy_from_uint64_little_endian(
		 &( image_data[ 592 ] ),
		 (uint64_t) 0 );
	}
	if( num_data_areas == 0 )
	{
		/* Metadata area descriptors start right after 0,0 terminator at offset 600
		 */
		if( num_metadata_areas >= 1 )
		{
			byte_stream_copy_from_uint64_little_endian(
			 &( image_data[ 600 ] ),
			 (uint64_t) 4096 );

			byte_stream_copy_from_uint64_little_endian(
			 &( image_data[ 608 ] ),
			 (uint64_t) 4096 );
		}
	}
	else
	{
		/* Metadata area descriptors start at offset 616
		 */
		if( num_metadata_areas >= 1 )
		{
			byte_stream_copy_from_uint64_little_endian(
			 &( image_data[ 616 ] ),
			 (uint64_t) 4096 );

			byte_stream_copy_from_uint64_little_endian(
			 &( image_data[ 624 ] ),
			 (uint64_t) 4096 );
		}
		if( num_metadata_areas >= 2 )
		{
			byte_stream_copy_from_uint64_little_endian(
			 &( image_data[ 632 ] ),
			 (uint64_t) 4096 );

			byte_stream_copy_from_uint64_little_endian(
			 &( image_data[ 640 ] ),
			 (uint64_t) 4096 );
		}
	}
	if( libvslvm_checksum_calculate_weak_crc32(
	     &pv_checksum,
	     &( image_data[ 532 ] ),
	     512 - 20,
	     0xf597a6cfUL,
	     error ) != 1 )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 528 ] ),
	 pv_checksum );

	if( metadata_text != NULL )
	{
		metadata_size = narrow_string_length(
		                 metadata_text );

		if( memory_copy(
		     &( image_data[ 4608 ] ),
		     metadata_text,
		     metadata_size ) == NULL )
		{
			return( -1 );
		}
		if( libvslvm_checksum_calculate_weak_crc32(
		     &metadata_checksum,
		     &( image_data[ 4608 ] ),
		     metadata_size,
		     0xf597a6cfUL,
		     error ) != 1 )
		{
			return( -1 );
		}
	}
	if( memory_copy(
	     &( image_data[ 4100 ] ),
	     "\x20LVM2\x20x[5A%r0N*>",
	     16 ) == NULL )
	{
		return( -1 );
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

	if( num_raw_locations >= 1 )
	{
		byte_stream_copy_from_uint64_little_endian(
		 &( image_data[ 4136 ] ),
		 (uint64_t) 512 );

		byte_stream_copy_from_uint64_little_endian(
		 &( image_data[ 4144 ] ),
		 (uint64_t) metadata_size );

		byte_stream_copy_from_uint32_little_endian(
		 &( image_data[ 4152 ] ),
		 metadata_checksum );

		byte_stream_copy_from_uint32_little_endian(
		 &( image_data[ 4156 ] ),
		 (uint32_t) 0 );
	}
	if( libvslvm_checksum_calculate_weak_crc32(
	     &mda_checksum,
	     &( image_data[ 4100 ] ),
	     508,
	     0xf597a6cfUL,
	     error ) != 1 )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 4096 ] ),
	 mda_checksum );

	return( 1 );
}

/* Tests handle wide open, physical volume error paths, open_read error paths,
 * signal_abort, get_volume_group, and memory fault injection
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_handle_open_and_error_paths(
     void )
{
	const char *metadata_text =
	    "testvg {\n"
	    "\tid = \"123456-1234-1234-1234-1234-1234-123456\"\n"
	    "\tseqno = 1\n"
	    "\tformat = \"lvm2\"\n"
	    "\textent_size = 128\n"
	    "\tmax_lv = 0\n"
	    "\tmax_pv = 0\n"
	    "\tphysical_volumes {\n"
	    "\t\tpv0 {\n"
	    "\t\t\tid = \"abcdef-1234-5678-9012-3456-7890-123456\"\n"
	    "\t\t\tdevice = \"/dev/loop0\"\n"
	    "\t\t\tdev_size = 144\n"
	    "\t\t\tpe_start = 16\n"
	    "\t\t\tpe_count = 1\n"
	    "\t\t}\n"
	    "\t}\n"
	    "\tlogical_volumes {\n"
	    "\t\tlv0 {\n"
	    "\t\t\tid = \"fedcba-4321-8765-2109-6543-0987-654321\"\n"
	    "\t\t\tsegment_count = 1\n"
	    "\t\t\tsegment1 {\n"
	    "\t\t\t\tstart_extent = 0\n"
	    "\t\t\t\textent_count = 1\n"
	    "\t\t\t\ttype = \"striped\"\n"
	    "\t\t\t\tstripe_count = 1\n"
	    "\t\t\t\tstripes = [\n"
	    "\t\t\t\t\t\"pv0\", 0\n"
	    "\t\t\t\t]\n"
	    "\t\t\t}\n"
	    "\t\t}\n"
	    "\t}\n"
	    "}\n";

	char filename_buffer[ 32 ]                     = "vslvm_test_handle2.tmp";
	char *filenames[ 2 ];
	FILE *stream                                   = NULL;
	libbfio_handle_t *file_io_handle               = NULL;
	libbfio_pool_t *file_io_pool                   = NULL;
	libcerror_error_t *error                       = NULL;
	libvslvm_handle_t *handle                      = NULL;
	libvslvm_internal_handle_t *internal_handle    = NULL;
	libvslvm_io_handle_t *saved_io_handle          = NULL;
	libvslvm_volume_group_t *volume_group          = NULL;
	uint8_t *image_data                            = NULL;
	void *memset_result                            = NULL;
	size_t image_data_size                         = 16384;
	size_t write_count                             = 0;
	int entry_index                                = 0;
	int result                                     = 0;
	int saved_access_flags                         = 0;

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	wchar_t wide_filename_buffer[ 32 ]             = L"vslvm_test_handle2.tmp";
	wchar_t *wide_filenames[ 2 ];
#endif
#if defined( HAVE_VSLVM_TEST_MEMORY )
	int number_of_malloc_fail_tests                = 32;
	int test_number                                = 0;
#endif

	filenames[ 0 ] = filename_buffer;
	filenames[ 1 ] = filename_buffer;

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	wide_filenames[ 0 ] = wide_filename_buffer;
	wide_filenames[ 1 ] = wide_filename_buffer;
#endif

	image_data = (uint8_t *) memory_allocate(
	                          image_data_size );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "image_data",
	 image_data );

	result = vslvm_test_handle_build_synthetic_image(
	          image_data,
	          image_data_size,
	          1,
	          1,
	          1,
	          metadata_text,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	stream = file_stream_open(
	          filename_buffer,
	          FILE_STREAM_BINARY_OPEN_WRITE );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	write_count = file_stream_write(
	               stream,
	               image_data,
	               image_data_size );

	VSLVM_TEST_ASSERT_EQUAL_SIZE(
	 "write_count",
	 write_count,
	 image_data_size );

	result = file_stream_close(
	          stream );
	stream = NULL;

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test libvslvm_handle_signal_abort error and regular cases
	 */
	result = libvslvm_handle_initialize(
	          &handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_handle = (libvslvm_internal_handle_t *) handle;

	result = libvslvm_handle_signal_abort(
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	saved_io_handle            = internal_handle->io_handle;
	internal_handle->io_handle = NULL;

	result = libvslvm_handle_signal_abort(
	          handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	internal_handle->io_handle = saved_io_handle;

	result = libvslvm_handle_signal_abort(
	          handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_handle->io_handle->abort = 0;

	/* Test libvslvm_handle_get_volume_group error and empty cases
	 */
	result = libvslvm_handle_get_volume_group(
	          NULL,
	          &volume_group,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_handle_get_volume_group(
	          handle,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	volume_group = (libvslvm_volume_group_t *) 0x12345678UL;

	result = libvslvm_handle_get_volume_group(
	          handle,
	          &volume_group,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	volume_group = NULL;

	/* Handle has no metadata yet -> get_volume_group and PV opens return -1
	 */
	result = libvslvm_handle_get_volume_group(
	          handle,
	          &volume_group,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_handle_open_physical_volume_files(
	          handle,
	          filenames,
	          1,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	result = libvslvm_handle_open_physical_volume_files_wide(
	          handle,
	          wide_filenames,
	          1,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	result = libbfio_pool_initialize(
	          &file_io_pool,
	          1,
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_handle_open_physical_volume_files_file_io_pool(
	          handle,
	          file_io_pool,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_internal_handle_open_read_data_area_table(
	          internal_handle,
	          file_io_pool,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Now attach an empty metadata (no volume group) -> get_volume_group returns 0, PV opens return 1
	 */
	result = libvslvm_metadata_initialize(
	          &( internal_handle->metadata ),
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
	 0 );

	result = libvslvm_handle_open_physical_volume_files(
	          handle,
	          filenames,
	          1,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	result = libvslvm_handle_open_physical_volume_files_wide(
	          handle,
	          wide_filenames,
	          1,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	result = libvslvm_handle_open_physical_volume_files_file_io_pool(
	          handle,
	          file_io_pool,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_internal_handle_open_read_data_area_table(
	          internal_handle,
	          file_io_pool,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_metadata_free(
	          &( internal_handle->metadata ),
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_internal_handle_open_read_data_area_table(
	          NULL,
	          file_io_pool,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_internal_handle_open_read_data_area_table(
	          internal_handle,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_handle_open_physical_volume_files_file_io_pool(
	          NULL,
	          file_io_pool,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_handle_open_physical_volume_files_file_io_pool(
	          handle,
	          NULL,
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

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	/* Test libvslvm_handle_open_wide error cases
	 */
	result = libvslvm_handle_open_wide(
	          NULL,
	          wide_filename_buffer,
	          LIBVSLVM_OPEN_READ,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_handle_open_wide(
	          handle,
	          NULL,
	          LIBVSLVM_OPEN_READ,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_handle_open_wide(
	          handle,
	          wide_filename_buffer,
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_handle_open_wide(
	          handle,
	          wide_filename_buffer,
	          LIBVSLVM_OPEN_WRITE,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_handle_open_wide(
	          handle,
	          L"vslvm_test_nonexistent_wide.tmp",
	          LIBVSLVM_OPEN_READ,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_VSLVM_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		vslvm_test_malloc_attempts_before_fail = test_number;

		result = libvslvm_handle_open_wide(
		          handle,
		          wide_filename_buffer,
		          LIBVSLVM_OPEN_READ,
		          &error );

		if( vslvm_test_malloc_attempts_before_fail != -1 )
		{
			vslvm_test_malloc_attempts_before_fail = -1;

			if( result == 1 )
			{
				libvslvm_handle_close(
				 handle,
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
#endif /* defined( HAVE_VSLVM_TEST_MEMORY ) */

	/* Test regular libvslvm_handle_open_wide
	 */
	result = libvslvm_handle_open_wide(
	          handle,
	          wide_filename_buffer,
	          LIBVSLVM_OPEN_READ,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test libvslvm_handle_open_physical_volume_files_wide error cases
	 */
	result = libvslvm_handle_open_physical_volume_files_wide(
	          NULL,
	          wide_filenames,
	          1,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_handle_open_physical_volume_files_wide(
	          handle,
	          NULL,
	          1,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_handle_open_physical_volume_files_wide(
	          handle,
	          wide_filenames,
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_handle_open_physical_volume_files_wide(
	          handle,
	          wide_filenames,
	          2,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	wide_filenames[ 0 ] = NULL;

	result = libvslvm_handle_open_physical_volume_files_wide(
	          handle,
	          wide_filenames,
	          1,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	wide_filenames[ 0 ] = L"vslvm_test_nonexistent_pv_wide.tmp";

	result = libvslvm_handle_open_physical_volume_files_wide(
	          handle,
	          wide_filenames,
	          1,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	wide_filenames[ 0 ] = wide_filename_buffer;

#if defined( HAVE_VSLVM_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		vslvm_test_malloc_attempts_before_fail = test_number;

		result = libvslvm_handle_open_physical_volume_files_wide(
		          handle,
		          wide_filenames,
		          1,
		          &error );

		if( vslvm_test_malloc_attempts_before_fail != -1 )
		{
			vslvm_test_malloc_attempts_before_fail = -1;

			if( result == 1 )
			{
				libvslvm_handle_close(
				 handle,
				 NULL );

				result = libvslvm_handle_open_wide(
				          handle,
				          wide_filename_buffer,
				          LIBVSLVM_OPEN_READ,
				          &error );

				VSLVM_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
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
#endif /* defined( HAVE_VSLVM_TEST_MEMORY ) */

	/* Test regular libvslvm_handle_open_physical_volume_files_wide
	 */
	result = libvslvm_handle_open_physical_volume_files_wide(
	          handle,
	          wide_filenames,
	          1,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test already-set error case
	 */
	result = libvslvm_handle_open_physical_volume_files_wide(
	          handle,
	          wide_filenames,
	          1,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libvslvm_internal_handle_open_physical_volume_file_wide error cases
	 */
	result = libbfio_pool_initialize(
	          &file_io_pool,
	          1,
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_internal_handle_open_physical_volume_file_wide(
	          NULL,
	          file_io_pool,
	          0,
	          wide_filename_buffer,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_internal_handle_open_physical_volume_file_wide(
	          internal_handle,
	          file_io_pool,
	          0,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_internal_handle_open_physical_volume_file_wide(
	          internal_handle,
	          file_io_pool,
	          0,
	          L"vslvm_test_nonexistent_pv_wide.tmp",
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

	/* Test libvslvm_handle_free on still-opened handle (calls close internally)
	 */
	result = libvslvm_handle_free(
	          &handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
#else
	result = libvslvm_handle_free(
	          &handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	/* Test narrow open + physical volume files error cases and pool/access flag errors
	 */
	result = libvslvm_handle_initialize(
	          &handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_handle = (libvslvm_internal_handle_t *) handle;

#if defined( HAVE_VSLVM_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		vslvm_test_malloc_attempts_before_fail = test_number;

		result = libvslvm_handle_open(
		          handle,
		          filename_buffer,
		          LIBVSLVM_OPEN_READ,
		          &error );

		if( vslvm_test_malloc_attempts_before_fail != -1 )
		{
			vslvm_test_malloc_attempts_before_fail = -1;

			if( result == 1 )
			{
				libvslvm_handle_close(
				 handle,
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
#endif /* defined( HAVE_VSLVM_TEST_MEMORY ) */

	result = libvslvm_handle_open(
	          handle,
	          filename_buffer,
	          LIBVSLVM_OPEN_READ,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test narrow open_physical_volume_files error cases
	 */
	result = libvslvm_handle_open_physical_volume_files(
	          handle,
	          filenames,
	          2,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	filenames[ 0 ] = NULL;

	result = libvslvm_handle_open_physical_volume_files(
	          handle,
	          filenames,
	          1,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	filenames[ 0 ] = "vslvm_test_nonexistent_pv.tmp";

	result = libvslvm_handle_open_physical_volume_files(
	          handle,
	          filenames,
	          1,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	filenames[ 0 ] = filename_buffer;

#if defined( HAVE_VSLVM_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		vslvm_test_malloc_attempts_before_fail = test_number;

		result = libvslvm_handle_open_physical_volume_files(
		          handle,
		          filenames,
		          1,
		          &error );

		if( vslvm_test_malloc_attempts_before_fail != -1 )
		{
			vslvm_test_malloc_attempts_before_fail = -1;

			if( result == 1 )
			{
				libvslvm_handle_close(
				 handle,
				 NULL );

				result = libvslvm_handle_open(
				          handle,
				          filename_buffer,
				          LIBVSLVM_OPEN_READ,
				          &error );

				VSLVM_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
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
#endif /* defined( HAVE_VSLVM_TEST_MEMORY ) */

	/* Test open_physical_volume_files_file_io_pool with wrong handle count
	 */
	result = libbfio_pool_initialize(
	          &file_io_pool,
	          2,
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_handle_open_physical_volume_files_file_io_pool(
	          handle,
	          file_io_pool,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test internal_handle_open_read_data_area_table with wrong handle count
	 */
	result = libvslvm_internal_handle_open_read_data_area_table(
	          internal_handle,
	          file_io_pool,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test internal_handle_open_physical_volume_file_io_handle access flag and pool index errors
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
	          image_data,
	          image_data_size,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	saved_access_flags            = internal_handle->access_flags;
	internal_handle->access_flags = 0;

	result = libvslvm_internal_handle_open_physical_volume_file_io_handle(
	          internal_handle,
	          file_io_pool,
	          0,
	          file_io_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	internal_handle->access_flags = LIBVSLVM_ACCESS_FLAG_WRITE;

	result = libvslvm_internal_handle_open_physical_volume_file_io_handle(
	          internal_handle,
	          file_io_pool,
	          0,
	          file_io_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	internal_handle->access_flags = saved_access_flags;

	/* Out of bounds pool index triggers libbfio_pool_set_handle fail + on_error close
	 */
	result = libvslvm_internal_handle_open_physical_volume_file_io_handle(
	          internal_handle,
	          file_io_pool,
	          99,
	          file_io_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbfio_handle_free(
	          &file_io_handle,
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

	/* Test open_read_data_area_table with PV image that has 0 data area descriptors
	 */
	result = vslvm_test_handle_build_synthetic_image(
	          image_data,
	          image_data_size,
	          0,
	          1,
	          1,
	          metadata_text,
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

	result = libvslvm_internal_handle_open_read_data_area_table(
	          internal_handle,
	          file_io_pool,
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

	/* Test open_read_data_area_table with corrupt PV label (all zeroes -> read fails)
	 */
	memset_result = memory_set(
	                 image_data,
	                 0,
	                 image_data_size );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );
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
	          image_data,
	          64,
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

	result = libvslvm_internal_handle_open_read_data_area_table(
	          internal_handle,
	          file_io_pool,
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

	result = libvslvm_handle_close(
	          handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test libvslvm_internal_handle_open_read error cases
	 */
	result = libvslvm_internal_handle_open_read(
	          NULL,
	          file_io_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvslvm_internal_handle_open_read(
	          internal_handle,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 1. Empty image (no PV label -> result == 0)
	 */
	memset_result = memory_set(
	                 image_data,
	                 0,
	                 image_data_size );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );
	result = libbfio_memory_range_set(
	          file_io_handle,
	          image_data,
	          image_data_size,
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
	 -1 );

	libcerror_error_free(
	 &error );

	/* 2. Image with 0 metadata areas
	 */
	result = vslvm_test_handle_build_synthetic_image(
	          image_data,
	          image_data_size,
	          1,
	          0,
	          1,
	          metadata_text,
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
	 -1 );

	libcerror_error_free(
	 &error );

	/* 3. Image with 2 metadata areas (unsupported)
	 */
	result = vslvm_test_handle_build_synthetic_image(
	          image_data,
	          image_data_size,
	          1,
	          2,
	          1,
	          metadata_text,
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
	 -1 );

	libcerror_error_free(
	 &error );

	/* 4. Image with corrupt metadata area header
	 */
	result = vslvm_test_handle_build_synthetic_image(
	          image_data,
	          image_data_size,
	          1,
	          1,
	          1,
	          metadata_text,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	image_data[ 4100 ] = 0xff;

	result = libvslvm_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBVSLVM_OPEN_READ,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* 5. Image with 0 raw location descriptors
	 */
	result = vslvm_test_handle_build_synthetic_image(
	          image_data,
	          image_data_size,
	          1,
	          1,
	          0,
	          metadata_text,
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
	 -1 );

	libcerror_error_free(
	 &error );

	/* 6. Image with corrupt metadata text
	 */
	result = vslvm_test_handle_build_synthetic_image(
	          image_data,
	          image_data_size,
	          1,
	          1,
	          1,
	          "invalid metadata without braces\n",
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
	 -1 );

	libcerror_error_free(
	 &error );

	/* 7. Valid image with malloc fault injection across open_read
	 */
	result = vslvm_test_handle_build_synthetic_image(
	          image_data,
	          image_data_size,
	          1,
	          1,
	          1,
	          metadata_text,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_VSLVM_TEST_MEMORY )
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		vslvm_test_malloc_attempts_before_fail = test_number;

		result = libvslvm_handle_open_file_io_handle(
		          handle,
		          file_io_handle,
		          LIBVSLVM_OPEN_READ,
		          &error );

		if( vslvm_test_malloc_attempts_before_fail != -1 )
		{
			vslvm_test_malloc_attempts_before_fail = -1;

			if( result == 1 )
			{
				libvslvm_handle_close(
				 handle,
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
#endif /* defined( HAVE_VSLVM_TEST_MEMORY ) */

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvslvm_handle_free(
	          &handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 filename_buffer );

	memory_free(
	 image_data );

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
	if( handle != NULL )
	{
		libvslvm_handle_free(
		 &handle,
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
	remove(
	 filename_buffer );

	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	libcerror_error_t *error   = NULL;
	libvslvm_handle_t *handle  = NULL;
	system_character_t *source = NULL;
	system_integer_t option    = 0;
	int result                 = 0;

	while( ( option = vslvm_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
#if defined( HAVE_DEBUG_OUTPUT ) && defined( VSLVM_TEST_HANDLE_VERBOSE )
	libvslvm_notify_set_verbose(
	 1 );
	libvslvm_notify_set_stream(
	 stderr,
	 NULL );
#endif

	VSLVM_TEST_RUN(
	 "libvslvm_handle_initialize",
	 vslvm_test_handle_initialize );

	VSLVM_TEST_RUN(
	 "libvslvm_handle_free",
	 vslvm_test_handle_free );

#if defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT )

	VSLVM_TEST_RUN(
	 "libvslvm_handle_open_file_io_handle_memory",
	 vslvm_test_handle_open_file_io_handle_memory );

	VSLVM_TEST_RUN(
	 "libvslvm_handle_open_file_and_physical_volumes",
	 vslvm_test_handle_open_file_and_physical_volumes );

	VSLVM_TEST_RUN(
	 "libvslvm_handle_open_and_error_paths",
	 vslvm_test_handle_open_and_error_paths );

#endif /* defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT ) */

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( source != NULL )
	{
		VSLVM_TEST_RUN_WITH_ARGS(
		 "libvslvm_handle_open",
		 vslvm_test_handle_open,
		 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		VSLVM_TEST_RUN_WITH_ARGS(
		 "libvslvm_handle_open_wide",
		 vslvm_test_handle_open_wide,
		 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

#if defined( LIBVSLVM_HAVE_BFIO )

		/* TODO add test for libvslvm_handle_open_file_io_handle
		 */

#endif /* defined( LIBVSLVM_HAVE_BFIO ) */

		VSLVM_TEST_RUN(
		 "libvslvm_handle_close",
		 vslvm_test_handle_close );

		VSLVM_TEST_RUN_WITH_ARGS(
		 "libvslvm_handle_open_close",
		 vslvm_test_handle_open_close,
		 source );

		/* Initialize test
		 */
		result = vslvm_test_handle_open_source(
		          &handle,
		          source,
		          &error );

		VSLVM_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSLVM_TEST_ASSERT_IS_NOT_NULL(
		 "handle",
		 handle );

		VSLVM_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		VSLVM_TEST_RUN_WITH_ARGS(
		 "libvslvm_handle_signal_abort",
		 vslvm_test_handle_signal_abort,
		 handle );

		/* TODO: add tests for libvslvm_handle_open_physical_volume_files
		 */

		/* TODO: add tests for libvslvm_handle_open_physical_volume_files_wide
		 */

		/* TODO: add tests for libvslvm_handle_open_physical_volume_files_file_io_pool
		 */

#if defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT )

		/* TODO: add tests for libvslvm_handle_open_physical_volume_file
		 */

		/* TODO: add tests for libvslvm_handle_open_physical_volume_file_wide
		 */

		/* TODO: add tests for libvslvm_handle_open_physical_volume_file_io_handle
		 */

		/* TODO: add tests for libvslvm_handle_open_read_data_area_table
		 */

		/* TODO: add tests for libvslvm_handle_open_read
		 */

#endif /* defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT ) */

		VSLVM_TEST_RUN_WITH_ARGS(
		 "libvslvm_handle_get_volume_group",
		 vslvm_test_handle_get_volume_group,
		 handle );

		/* Clean up
		 */
		result = vslvm_test_handle_close_source(
		          &handle,
		          &error );

		VSLVM_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		VSLVM_TEST_ASSERT_IS_NULL(
		 "handle",
		 handle );

		VSLVM_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		vslvm_test_handle_close_source(
		 &handle,
		 NULL );
	}
	return( EXIT_FAILURE );
}

