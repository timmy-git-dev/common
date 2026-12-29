#include "sys/platform/os.hh"

#if CMN_SYS_OS_LIN || CMN_SYS_OS_MAC

    #include "syscall/util/path.hh"

    namespace cmn::syscall::util::path
    {
        // TODO: thread_local broken due to _tls_index, should fix cuz actually useful.

        /// "/dir_a/dir_b" + "dir_c/file.d" -> "/dir_a/dir_b/dir_c/file.d"
        s64 from_relative(const c08 * _exposedPath, const s64 _exposedPathLength, const c08 * _nativePath, const s64 _nativePathLength, c08 * _output)
        {
            s64 _outputIndex      = 0;
            s64 _exposedPathIndex = 0;
            s64 _nativePathIndex  = 0;

            while (_exposedPathIndex < _exposedPathLength) { _output[_outputIndex++] = _exposedPath[_exposedPathIndex++]; }
            _output[_outputIndex++] = '/';
            while (_nativePathIndex  < _nativePathLength ) { _output[_outputIndex++] = _nativePath [_nativePathIndex ++]; }

            return _outputIndex;
        }
        /// N/A + "/dir_c/file.d" -> "/dir_c/file.d"
        s64 from_absolute(const c08 * _nativePath, const s64 _nativePathLength, c08 * _output)
        {
            s64 _outputIndex = 0;

            _output[_outputIndex++] = '/';

            s64 _nativePathIndex = 0;
            while (_nativePathIndex < _nativePathLength)
            {
                _output[_outputIndex++] = _nativePath[_nativePathIndex];
            }

            return _outputIndex;
        }
    }
#endif