#pragma once

#include "sys/platform/os.hh"

#if CMN_SYS_OS_LIN || CMN_SYS_OS_MAC
    #include "type/alias.hh"
#elif CMN_SYS_OS_WIN
    #include "syscall/win/type.hh"
#endif

namespace cmn::syscall::util::path
{
    #if CMN_SYS_OS_LIN || CMN_SYS_OS_MAC

        /// "/dir_a/dir_b" + "dir_c/file.d" -> "/dir_a/dir_b/dir_c/file.d"
        s64  from_relative(const c08 * _exposedPath, const s64 _exposedPathLength, const c08 * _nativePath, const s64 _nativePathLength, c08 * _output);
        /// N/A + "/dir_c/file.d" -> "/dir_c/file.d"
        void from_absolute(const c08 * _nativePath, const s64 _nativePathLength, c08 * _output);

    #elif CMN_SYS_OS_WIN

        /// "/C:/dir_a/dir_b" + "\dir_c\file.d" -> "/C:/dir_c/file.d"
        s64 from_rooted(const c08 * _exposedPath, const s64 _exposedPathLength, const UNICODE_STRING _nativePath, c08 * _output);
        /// "/C:/dir_a/dir_b" + "dir_c\file.d" -> "/C:/dir_a/dir_b/dir_c/file.d"
        s64 from_relative(const c08 * _exposedPath, const s64 _exposedPathLength, const UNICODE_STRING _nativePath, c08 * _output);
        /// N/A + "C:/dir_c/file.d" -> "/C:/dir_c/file.d"
        s64 from_absolute(const UNICODE_STRING _nativePath, c08 * _output);

        /// "/C:/dir_a/dir_b/../file.c" -> "\??\C:\dir_a\file.c"
        UNICODE_STRING to_native(const c08 * _exposedPath, const s64 _exposedPathLength);

    #endif
}