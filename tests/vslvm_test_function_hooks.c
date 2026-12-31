/*
 * Function hooks for testing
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
#include <types.h>

#if defined( HAVE_SIGNAL_H )
#include <signal.h>
#endif

#if defined( HAVE_STDIO_H )
#include <stdio.h>
#endif

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#if !defined( __USE_GNU )
#define __USE_GNU
#define VSLVM_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>
#include <stdarg.h>

#if defined( VSLVM_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef VSLVM_TEST_DEFINITION_GNU
#endif
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */

#include "vslvm_test_function_hooks.h"

#if defined( VSLVM_TEST_FUNCTION_HOOKS )

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )

static int (*vslvm_test_real_vfprintf)( FILE *, const char *, va_list ) = NULL;
int vslvm_test_fprintf_attempts_before_fail                             = -1;

/* Custom fprintf for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the number of characters printed or -1 on error
 */
int fprintf(
     FILE *stream,
     const char *format,
     ... )
{
	va_list argument_list;

	int result = 0;

	if( vslvm_test_real_vfprintf == NULL )
	{
		vslvm_test_real_vfprintf = dlsym(
		                            RTLD_NEXT,
		                            "vfprintf" );

		if( vslvm_test_real_vfprintf == NULL )
		{
			return( -1 );
		}
	}
	if( vslvm_test_fprintf_attempts_before_fail == 0 )
	{
		vslvm_test_fprintf_attempts_before_fail = -1;

		return( -1 );
	}
	else if( vslvm_test_fprintf_attempts_before_fail > 0 )
	{
		vslvm_test_fprintf_attempts_before_fail--;
	}
	va_start(
	 argument_list,
	 format );

	result = vslvm_test_real_vfprintf(
	          stream,
	          format,
	          argument_list );

	va_end(
	 argument_list );

	return( result );
}

static int (*vslvm_test_real_fclose)( FILE * ) = NULL;
int vslvm_test_fclose_attempts_before_fail     = -1;

/* Custom fclose for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 on success or EOF on error
 */
int fclose(
     FILE *stream )
{
	if( vslvm_test_real_fclose == NULL )
	{
		vslvm_test_real_fclose = dlsym(
		                          RTLD_NEXT,
		                          "fclose" );

		if( vslvm_test_real_fclose == NULL )
		{
			return( EOF );
		}
	}
	if( vslvm_test_fclose_attempts_before_fail == 0 )
	{
		vslvm_test_fclose_attempts_before_fail = -1;

		return( EOF );
	}
	else if( vslvm_test_fclose_attempts_before_fail > 0 )
	{
		vslvm_test_fclose_attempts_before_fail--;
	}
	return( vslvm_test_real_fclose(
	         stream ) );
}

#if defined( HAVE_SIGNAL_H )

/* The type of a signal handler function
 */
typedef void (*vslvm_test_sighandler_t)( int );

static vslvm_test_sighandler_t (*vslvm_test_real_signal)( int, vslvm_test_sighandler_t ) = NULL;
int vslvm_test_signal_attempts_before_fail                                               = -1;

/* Custom signal for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the previous handler on success or SIG_ERR on error
 */
vslvm_test_sighandler_t signal(
                         int signum,
                         vslvm_test_sighandler_t handler )
{
	if( vslvm_test_real_signal == NULL )
	{
		vslvm_test_real_signal = dlsym(
		                          RTLD_NEXT,
		                          "signal" );

		if( vslvm_test_real_signal == NULL )
		{
			return( SIG_ERR );
		}
	}
	if( vslvm_test_signal_attempts_before_fail == 0 )
	{
		vslvm_test_signal_attempts_before_fail = -1;

		return( SIG_ERR );
	}
	else if( vslvm_test_signal_attempts_before_fail > 0 )
	{
		vslvm_test_signal_attempts_before_fail--;
	}
	return( vslvm_test_real_signal(
	         signum,
	         handler ) );
}

#endif /* defined( HAVE_SIGNAL_H ) */
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */
#endif /* defined( VSLVM_TEST_FUNCTION_HOOKS ) */
