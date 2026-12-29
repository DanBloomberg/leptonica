/*====================================================================*
 -  Copyright (C) 2001 Leptonica.  All rights reserved.
 -
 -  Redistribution and use in source and binary forms, with or without
 -  modification, are permitted provided that the following conditions
 -  are met:
 -  1. Redistributions of source code must retain the above copyright
 -     notice, this list of conditions and the following disclaimer.
 -  2. Redistributions in binary form must reproduce the above
 -     copyright notice, this list of conditions and the following
 -     disclaimer in the documentation and/or other materials
 -     provided with the distribution.
 -
 -  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 -  ``AS IS'' AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 -  LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 -  A PARTICULAR PURPOSE ARE DISCLAIMED.  IN NO EVENT SHALL ANY
 -  CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 -  EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 -  PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
 -  PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY
 -  OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
 -  NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 -  SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *====================================================================*/

#ifndef  LEPTONICA_UTILS_INTERNAL_H
#define  LEPTONICA_UTILS_INTERNAL_H

/*!
 * \file utils_internal.h
 *
 * <pre>
 *    This file is internal; it is not part of the public interface.
 *    It has the prototypes of functions that are used in more than one
 *    file of the library, but are not meant for applications.  They
 *    are not in allheaders.h, and they are not exported from a
 *    Windows DLL.
 *
 *    The definitions of these functions are between
 *        #ifndef NO_PROTOS
 *        #endif
 *    so that xtractprotos, which defines NO_PROTOS, does not see them
 *    when it generates allheaders.h.
 *
 *    Include this file after allheaders.h.
 *
 *    Floating point numbers as strings, independent of the locale
 *    (in utils2.c)
 *           char      *l_formatFloat()
 *           l_ok       l_parseFloat()
 * </pre>
 */

#ifdef __cplusplus
extern "C" {
#endif  /* __cplusplus */

extern char * l_formatFloat ( char *buf, size_t size, l_int32 width, l_int32 precision, l_float64 val );
extern l_ok l_parseFloat ( const char *str, l_float64 *pval, const char **pend );

#ifdef __cplusplus
}
#endif  /* __cplusplus */

#endif  /* LEPTONICA_UTILS_INTERNAL_H */
