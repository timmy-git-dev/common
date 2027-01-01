#include "mem/copy.hh"
#include "syscall/uni/io.hh"

#include "syscall/uni/io-error.hh"
#include "syscall/uni/io-type.hh"
#include "type/cast.hh"

#if CMN_SYS_OS_LIN
    #include "syscall/lin/call.hh"
#elif CMN_SYS_OS_MAC
    #include "syscall/mac/call.hh"
#elif CMN_SYS_OS_WIN
    #include "syscall/util/path.hh"
    #include "syscall/win/call.hh"
    #include "syscall/win/func.hh"
#endif

namespace cmn::syscall::uni::io
{
    // Reusable buffer for internal path copying, mainly for windows UTF-8 <-> UTF-16 and POSIX <-> NT path resolution.
    // TODO: This is not correct for multi-threaded access and should be made into some thread_local thing or something?
    static c08 pathBuffer[4096];

    error::Result<s64, Cwd> cwd(c08* _outputBuffer, const s64 _capacity)
    {
        s64 _length = 0;
        Cwd _error  = Cwd::SUCCESS;

        #if CMN_SYS_OS_LIN

            // Obtain the cwd length or errno.
            i64 _status = lin::getcwd(pathBuffer, 4096);

            b08 _success = u64(_status) < -4095ul;
            if (!_success)
            {
                _error = Cwd(-_status);
                return { _length, _error };
            }

            // Exclude the null-terminator.
            _length = _status - 1;
            if (_capacity < _length)
            {
                _error = Cwd::SHORT_CAPACITY;
                return { _length, _error };
            }

            // Copy over the path, no cmn conversion needed.
            mem::copy(_outputBuffer, pathBuffer, _length);

        #elif CMN_SYS_OS_MAC

            // Attempt to open the "current" path.
            c08 _cwd[]  = ".";
            i64 _status = mac::openat(AT_FDCWD, user_addr_t(_cwd), O_RDONLY | O_DIRECTORY | O_CLOEXEC, 0);

            b08 _success = _status >= 0;
            if (!_success)
            {
                _error = Cwd(-_status);
                return { _length, _error };
            }

            // Attempt to get the string path of the cwd.
            i32 _fileDescriptor = _status;
                _status         = mac::sys_fcntl(_fileDescriptor, F_GETPATH, long(pathBuffer));

            // Close the cwd's file-descriptor regardless of fcntl's status.
            mac::sys_close(_fileDescriptor);

            _success = _status >= 0;
            if (!_success)
            {
                _error = Cwd(-_status);
                return { _length, _error };
            }

            // Find the length of the path.
            while (pathBuffer[_length] != '\0') { ++_length; }

            if (_capacity < _length)
            {
                _error = Cwd::SHORT_CAPACITY;
                return { _length, _error };
            }

            // Copy over the path, no cmn conversion needed.
            mem::copy(_outputBuffer, pathBuffer, _length);

        #elif CMN_SYS_OS_WIN

            // Obtain the DOS-path from the peb.
            // TODO: Add error-checking for when the PEB is invalid, i.e: fix how I actually obtain peb because this is really shit right now.
            UNICODE_STRING _cwd = syscall::win::get_peb()->ProcessParameters->CurrentDirectory.DosPath;
            _length = syscall::util::path::from_absolute(_cwd, pathBuffer);

            if (_capacity < _length)
            {
                _error = Cwd::SHORT_CAPACITY;
                return { _length, _error };
            }

            // Copy over the cmn-formatted cwd path.
            mem::copy(_outputBuffer, pathBuffer, _length);

        #endif

        return { _length, _error };
    }
    error::Result<Info, Query> query(const c08 * _path, const s64 _length)
    {
        Info  _info;
        Query _error = Query::SUCCESS;

        #if CMN_SYS_OS_LIN

            // Convert the path to a posix-based path with a null-terminator.
            mem::copy(pathBuffer, _path, _length);
            pathBuffer[_length] = '\0';

            // Obtain the path's statx info struct.
            struct lin::statx _stat;
            const i64 _status = lin::statx
            (
                -1,
                pathBuffer,
                AT_SYMLINK_NOFOLLOW,
                STATX_TYPE   |
                STATX_SIZE   |
                STATX_BLOCKS |
                STATX_NLINK  |
                STATX_INO    |
                STATX_BTIME  |
                STATX_ATIME  |
                STATX_MTIME  |
                STATX_CTIME,
                &_stat
            );

            b08 _success = u64(_status) < -4095ul;
            if (!_success)
            {
                _error = Query(-_status);
                return { _info, _error };
            }

            // Set the parsed/shared info among each OS.
            _info = Info
            {
                .type         = Type(_stat.stx_mode & 0xF000),

                .length       = s64 (_stat.stx_size         ),
                .allocated    = s64 (_stat.stx_blocks * 512 ),

                .linkCount    = s64 (_stat.stx_nlink        ),

                .id           = u64 (_stat.stx_ino          ),
                .filesystemID = u64 (_stat.stx_dev_major    ) << 32 |
                                u64 (_stat.stx_dev_minor    ),

                .created      = Time
                {
                    .seconds     = i64(_stat.stx_btime.tv_sec + 62167219200),
                    .nanoseconds = u64(_stat.stx_btime.tv_nsec             ),
                },
                .accessed     = Time
                {
                    .seconds     = i64(_stat.stx_atime.tv_sec + 62167219200),
                    .nanoseconds = u64(_stat.stx_atime.tv_nsec             ),
                },
                .edited       = Time
                {
                    .seconds     = i64(_stat.stx_mtime.tv_sec + 62167219200),
                    .nanoseconds = u64(_stat.stx_mtime.tv_nsec             ),
                },
                .updated      = Time
                {
                    .seconds     = i64(_stat.stx_ctime.tv_sec + 62167219200),
                    .nanoseconds = u64(_stat.stx_ctime.tv_nsec             ),
                },
            };

        #elif CMN_SYS_OS_MAC

            // TODO: Proper conversion funcs for posix, and probably polish up windows version too.
            // Convert the path to a posix-based path with a null-terminator.
            mem::copy(pathBuffer, _path, _length);
            pathBuffer[_length] = '\0';

            // Obtain the path's info struct.
            struct stat64 _stat;
            i64 _status = mac::fstatat64(-1, user_addr_t(pathBuffer), user_addr_t(&_stat), AT_SYMLINK_NOFOLLOW);

            bool _success = _status >= 0;
            if (!_success)
            {
                _error = Query(-_status);
                return { _info, _error };
            }

            // Set the parsed/shared info among each OS.
            _info = Info
            {
                .type         = Type(_stat.st_mode & 0xF000),

                .length       = s64 (_stat.st_size         ),
                .allocated    = s64 (_stat.st_blocks * 512 ),

                .linkCount    = s64 (_stat.st_nlink        ),

                .id           = u64 (_stat.st_ino          ),
                .filesystemID = u64 (_stat.st_dev          ),

                .created      = Time
                {
                    .seconds     = i64(_stat.st_birthtimespec.tv_sec + 62167219200),
                    .nanoseconds = u64(_stat.st_birthtimespec.tv_nsec             ),
                },
                .accessed     = Time
                {
                    .seconds     = i64(_stat.st_atimespec    .tv_sec + 62167219200),
                    .nanoseconds = u64(_stat.st_atimespec    .tv_nsec             ),
                },
                .edited       = Time
                {
                    .seconds     = i64(_stat.st_mtimespec    .tv_sec + 62167219200),
                    .nanoseconds = u64(_stat.st_mtimespec    .tv_nsec             ),
                },
                .updated      = Time
                {
                    .seconds     = i64(_stat.st_ctimespec    .tv_sec + 62167219200),
                    .nanoseconds = u64(_stat.st_ctimespec    .tv_nsec             ),
                },
            };

        #elif CMN_SYS_OS_WIN

            UNICODE_STRING _name = syscall::util::path::to_native(_path, _length);

            OBJECT_ATTRIBUTES _attributes =
            {
                .Length                   = sizeof(OBJECT_ATTRIBUTES),
                .RootDirectory            = nullptr,
                .ObjectName               = &_name,
                .Attributes               = OBJ_CASE_INSENSITIVE,
                .SecurityDescriptor       = nullptr,
                .SecurityQualityOfService = nullptr
            };
            FILE_STAT_BASIC_INFORMATION _stat;
            IO_STATUS_BLOCK _ioStatus;

            NTSTATUS _status = win::NtQueryInformationByName(&_attributes, &_ioStatus, &_stat, sizeof(_stat), FILE_INFORMATION_CLASS::FileStatBasicInformation);

            bool _success = _status >= 0;
            if (!_success)
            {
                _error = Query(_status);
                return { _info, _error };
            }

            // Set the parsed/shared info among each OS.
            _info = Info
            {
                .type         = _stat.FileAttributes & 0x0400u ? Type(_stat.ReparseTag) : Type(_stat.FileAttributes & 0x0010u),

                .length       = s64(_stat.EndOfFile         .QuadPart),
                .allocated    = s64(_stat.AllocationSize    .QuadPart),

                .linkCount    = s64(_stat.NumberOfLinks              ),

                .id           = u64(_stat.FileId            .QuadPart),
                .filesystemID = u64(_stat.VolumeSerialNumber.QuadPart),

                .created      = Time
                {
                    .seconds     = i64(_stat.CreationTime   .QuadPart / 10000000 + 50522745600),
                    .nanoseconds = u64(_stat.CreationTime   .QuadPart % 10000000 * 100        ),
                },
                .accessed     = Time
                {
                    .seconds     = i64(_stat.LastAccessTime .QuadPart / 10000000 + 50522745600),
                    .nanoseconds = u64(_stat.LastAccessTime .QuadPart % 10000000 * 100        ),
                },
                .edited       = Time
                {
                    .seconds     = i64(_stat.LastWriteTime  .QuadPart / 10000000 + 50522745600),
                    .nanoseconds = u64(_stat.LastWriteTime  .QuadPart % 10000000 * 100        ),
                },
                .updated      = Time
                {
                    .seconds     = i64(_stat.ChangeTime     .QuadPart / 10000000 + 50522745600),
                    .nanoseconds = u64(_stat.ChangeTime     .QuadPart % 10000000 * 100        ),
                },
            };

        #endif

        return { _info, _error };
    }

    namespace file
    {
        error::Result<Handle, Create> create(const c08 * _path, const s64 _length, const Permissions _permissions)
        {
            Handle _handle = 0;
            Create _error  = Create::SUCCESS;

            #if CMN_SYS_OS_LIN

                // Convert the path to a posix-based path with a null-terminator.
                mem::copy(pathBuffer, _path, _length);
                pathBuffer[_length] = '\0';

                // Convert the permissions to a proper posix permissions value.
                lin::mode_t _mode =
                    (cast<lin::mode_t>(_permissions.owner ) << 6) |
                    (cast<lin::mode_t>(_permissions.group ) << 3) |
                     cast<lin::mode_t>(_permissions.others);

                // Create the file within the given permissions.
                i64 _status = lin::openat(-1, pathBuffer, O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, _mode);

                b08 _success = u64(_status) < -4095ul;
                if (!_success)
                {
                    _error = Create(-_status);
                    return { _handle, _error };
                }

                // Attempt to set the actual requested permissions, note that openat applies umask and therefore is unreliable.
                Handle _file = _status;
                _status = lin::fchmod(_file, _mode);

                // Upon failure to set the appropriate rwx permissions, close and remove the created file.
                _success = u64(_status) < -4095ul;
                if (!_success)
                {
                    lin::close(_file);
                    lin::unlinkat(-1, pathBuffer, 0);

                    _error = Create(-_status);
                    return { _handle, _error };
                }

                _handle = _file;

            #elif CMN_SYS_OS_MAC

                // TODO: Proper conversion funcs for posix, and probably polish up windows version too.
                // Convert the path to a posix-based path with a null-terminator.
                mem::copy(pathBuffer, _path, _length);
                pathBuffer[_length] = '\0';

                // Convert the permissions to a proper posix permissions value.
                mode_t _mode =
                    (cast<mode_t>(_permissions.owner ) << 6) |
                    (cast<mode_t>(_permissions.group ) << 3) |
                     cast<mode_t>(_permissions.others);

                // Create the file within the given permissions.
                i64 _status = mac::openat(-1, user_addr_t(pathBuffer), O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, _mode);

                b08 _success = u64(_status) < -4095ul;
                if (!_success)
                {
                    _error = Create(-_status);
                    return { _handle, _error };
                }

                // Attempt to set the actual requested permissions, note that openat applies umask and therefore is unreliable.
                Handle _file = _status;
                _status = mac::fchmod(_file, _mode);

                // Upon failure to set the appropriate rwx permissions, close and remove the created file.
                _success = u64(_status) < -4095ul;
                if (!_success)
                {
                    mac::sys_close(_file);
                    mac::unlinkat(-1, user_addr_t(pathBuffer), 0);

                    _error = Create(-_status);
                    return { _handle, _error };
                }

                _handle = _file;

            #elif CMN_SYS_OS_WIN

                UNICODE_STRING _name = syscall::util::path::to_native(_path, _length);

                constexpr u32 _SID_MAX_SIZE = 68;

                alignas(8) u08 _userBuffer [sizeof(TOKEN_USER) + _SID_MAX_SIZE];
                alignas(8) u08 _groupBuffer[sizeof(TOKEN_PRIMARY_GROUP) + _SID_MAX_SIZE];

                HANDLE _token = nullptr;

                NTSTATUS _status = win::NtOpenProcessToken
                (
                    HANDLE(-1),
                    TOKEN_QUERY,
                    &_token
                );

                bool _success = _status >= 0;
                if (!_success)
                {
                    _error = Create(_status);
                    return { _handle, _error };
                }

                unsigned long _returnLength = 0;

                _status = win::NtQueryInformationToken
                (
                    _token,
                    TOKEN_INFORMATION_CLASS::TokenUser,
                    _userBuffer,
                    sizeof(_userBuffer),
                    &_returnLength
                );

                _success = _status >= 0;
                if (_success)
                {
                    _status = win::NtQueryInformationToken
                    (
                        _token,
                        TokenPrimaryGroup,
                        _groupBuffer,
                        sizeof(_groupBuffer),
                        &_returnLength
                    );
                }

                win::NtClose(_token);

                if (!_success)
                {
                    _error = Create(_status);
                    return { _handle, _error };
                }

                TOKEN_USER          * _user  = reinterpret_cast<TOKEN_USER          *>(_userBuffer );
                TOKEN_PRIMARY_GROUP * _group = reinterpret_cast<TOKEN_PRIMARY_GROUP *>(_groupBuffer);

                const u08 * _userSid  = cast_bits<const u08 *>(_user ->User.Sid    );
                const u08 * _groupSid = cast_bits<const u08 *>(_group->PrimaryGroup);

                if (_userSid == nullptr || _groupSid == nullptr || _userSid[1] > 15 || _groupSid[1] > 15)
                {
                    _error = Create(STATUS_INVALID_SID);
                    return { _handle, _error };
                }

                // S-1-1-0: Everyone.
                alignas(4) const u08 _everyoneSid[12] =
                {
                    1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0
                };

                auto _sidLength = [](const u08 * _sid) -> u32
                {
                    return 8 + static_cast<u32>(_sid[1]) * 4;
                };

                auto _permission_mask = [](Permission _permission) -> ACCESS_MASK
                {
                    return SYNCHRONIZE
                        | (-(b08)(_permission & READ)    & FILE_READ_DATA)
                        | (-(b08)(_permission & WRITE)   & (FILE_WRITE_DATA | FILE_APPEND_DATA))
                        | (-(b08)(_permission & EXECUTE) & FILE_EXECUTE);
                };

                // Construct the ACL manually.
                alignas(4) u08 _aclBuffer[sizeof(ACL) + 3 * (8 + _SID_MAX_SIZE)] = { };

                ACL * _acl = reinterpret_cast<ACL *>(_aclBuffer);

                _acl->AclRevision = ACL_REVISION;
                _acl->AclSize = sizeof(ACL);
                _acl->AceCount = 0;

                u32 _aclSize = sizeof(ACL);

                auto _addAce = [&](const u08 * _sid, ACCESS_MASK _mask) -> bool
                {
                    u32 _length = _sidLength(_sid);
                    u32 _size = 8 + _length;

                    if (_aclSize + _size > sizeof(_aclBuffer))
                    {
                        return false;
                    }

                    ACCESS_ALLOWED_ACE * _ace =
                        cast_bits<ACCESS_ALLOWED_ACE *>(_aclBuffer + _aclSize);

                    _ace->Header.AceType = ACCESS_ALLOWED_ACE_TYPE;
                    _ace->Header.AceFlags = 0;
                    _ace->Header.AceSize = static_cast<USHORT>(_size);
                    _ace->Mask = _mask;

                    u08 * _destination =
                        cast_bits<u08 *>(&_ace->SidStart);

                    for (u32 _i = 0; _i < _length; ++_i)
                    {
                        _destination[_i] = _sid[_i];
                    }

                    _aclSize += _size;
                    _acl->AclSize = static_cast<USHORT>(_aclSize);
                    ++_acl->AceCount;

                    return true;
                };

                if (!_addAce(_userSid, _permission_mask(_permissions.owner)) ||
                    !_addAce(_groupSid, _permission_mask(_permissions.group)) ||
                    !_addAce(_everyoneSid, _permission_mask(_permissions.others)))
                {
                    _error = Create(STATUS_BUFFER_TOO_SMALL);
                    return { _handle, _error };
                }

                // Construct an absolute security descriptor.
                SECURITY_DESCRIPTOR _descriptor = { };

                _descriptor.Revision = SECURITY_DESCRIPTOR_REVISION;
                _descriptor.Control = SE_DACL_PRESENT | SE_DACL_PROTECTED;
                _descriptor.Owner = cast_bits<PSID>(const_cast<u08 *>(_userSid));
                _descriptor.Group = cast_bits<PSID>(const_cast<u08 *>(_groupSid));
                _descriptor.Dacl = _acl;

                OBJECT_ATTRIBUTES _attributes =
                {
                    .Length                   = sizeof(OBJECT_ATTRIBUTES),
                    .RootDirectory            = nullptr,
                    .ObjectName               = &_name,
                    .Attributes               = OBJ_CASE_INSENSITIVE,
                    .SecurityDescriptor       = &_descriptor,
                    .SecurityQualityOfService = nullptr
                };

                IO_STATUS_BLOCK _ioStatus = { };
                HANDLE _file = nullptr;

                _status = win::NtCreateFile
                (
                    &_file,
                    _permission_mask(_permissions.owner),
                    &_attributes,
                    &_ioStatus,
                    nullptr,
                    FILE_ATTRIBUTE_NORMAL,
                    FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                    FILE_CREATE,
                    FILE_SYNCHRONOUS_IO_NONALERT | FILE_NON_DIRECTORY_FILE,
                    nullptr,
                    0
                );

                _success = _status >= 0;
                if (!_success)
                {
                    _error = Create(_status);
                    return { _handle, _error };
                }

                _handle = cast_bits<s64>(_file);

            #endif

            return { _handle, _error };
        }
        error::Result<void, Remove> remove(const c08 * _path, const s64 _length)
        {
            Remove _error = Remove::SUCCESS;

            #if CMN_SYS_OS_LIN

                // Copy over the posix path with an appended newline.
                mem::copy(pathBuffer, _path, _length);
                pathBuffer[_length] = '\0';

                // Attempt to delete the file.
                i64 _status = lin::unlinkat(-1, pathBuffer, 0);

                bool _success = u64(_status) < -4095ul;
                if (!_success)
                {
                    _error = Remove(_status);
                    return { _error };
                }

            #elif CMN_SYS_OS_MAC

                // Copy over the posix path with an appended newline.
                mem::copy(pathBuffer, _path, _length);
                pathBuffer[_length] = '\0';

                // Attempt to delete the file.
                i64 _status = mac::unlinkat(-1, user_addr_t(pathBuffer), 0);

                bool _success = u64(_status) < -4095ul;
                if (!_success)
                {
                    _error = Remove(-_status);
                    return { _error };
                }

            #elif CMN_SYS_OS_WIN

                UNICODE_STRING    _name       = syscall::util::path::to_native(_path, _length);
                OBJECT_ATTRIBUTES _attributes =
                {
                    .Length                   = sizeof(OBJECT_ATTRIBUTES),
                    .RootDirectory            = nullptr,
                    .ObjectName               = &_name,
                    .Attributes               = OBJ_CASE_INSENSITIVE,
                    .SecurityDescriptor       = nullptr,
                    .SecurityQualityOfService = nullptr
                };

                NTSTATUS _status = win::NtDeleteFile(&_attributes);

                bool _success = _status >= 0;
                if (!_success)
                {
                    _error = Remove(_status);
                    return { _error };
                }

            #endif

            return { _error };
        }
        error::Result<Handle, Open> open(const c08 * _path, const s64 _length, const Permission _permission)
        {
            Handle _handle = 0;
            Open   _error  = Open::SUCCESS;

            #if CMN_SYS_OS_LIN

                // Convert the path to a posix-based path with a null-terminator.
                mem::copy(pathBuffer, _path, _length);
                pathBuffer[_length] = '\0';

                // Convert the specified permissions into posix permissions. Note that although O_PATH exists on linux, because it does not
                // on mac, O_RDONLY is the "minimum" permission available, and thus, file descriptors cannot be obtained without opening.
                const int _perm =
                    (_permission & (~EXECUTE)) == READ_WRITE ? O_RDWR   :
                    (_permission & (~EXECUTE)) == WRITE      ? O_WRONLY :
                                                               O_RDONLY;

                // Attempt to open the file if it exists and the permissions are acceptable.
                i64 _status = lin::openat(-1, pathBuffer, _perm | O_CLOEXEC, 0);

                b08 _success = u64(_status) < -4095ul;
                if (!_success)
                {
                    _error = Open(-_status);
                    return { _handle, _error };
                }

                _handle = _status;

            #elif CMN_SYS_OS_MAC

                // Convert the path to a posix-based path with a null-terminator.
                mem::copy(pathBuffer, _path, _length);
                pathBuffer[_length] = '\0';

                // Convert the specified permissions into posix permissions, note that the execute flag is not taken
                // into account as each OS varies widely in how they handle execution permissions for open handles.
                const int _perm =
                    (_permission & (~EXECUTE)) == READ_WRITE ? O_RDWR   :
                    (_permission & (~EXECUTE)) == WRITE      ? O_WRONLY :
                                                               O_RDONLY;

                // Obtain the cwd length or errno.
                i64 _status = mac::openat(-1, user_addr_t(pathBuffer), _perm | O_CLOEXEC, 0);

                b08 _success = _status >= 0;
                if (!_success)
                {
                    _error = Open(-_status);
                    return { _handle, _error };
                }

                _handle = _status;

            #elif CMN_SYS_OS_WIN

                auto _permission_mask = [](Permission _permission) -> ACCESS_MASK
                {
                    return SYNCHRONIZE
                        | (-(b08)(_permission & READ)    & FILE_READ_DATA)
                        | (-(b08)(_permission & WRITE)   & (FILE_WRITE_DATA | FILE_APPEND_DATA))
                        | (-(b08)(_permission & EXECUTE) & FILE_EXECUTE);
                };

                UNICODE_STRING    _name       = syscall::util::path::to_native(_path, _length);
                OBJECT_ATTRIBUTES _attributes =
                {
                    .Length                   = sizeof(OBJECT_ATTRIBUTES),
                    .RootDirectory            = nullptr,
                    .ObjectName               = &_name,
                    .Attributes               = OBJ_CASE_INSENSITIVE,
                    .SecurityDescriptor       = nullptr,
                    .SecurityQualityOfService = nullptr
                };

                IO_STATUS_BLOCK _ioStatus = { };
                HANDLE          _file     = nullptr;

                NTSTATUS _status = win::NtOpenFile
                (
                    &_file,
                    _permission_mask(_permission),
                    &_attributes,
                    &_ioStatus,
                    FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                    FILE_SYNCHRONOUS_IO_NONALERT | FILE_NON_DIRECTORY_FILE
                );

                bool _success = _status >= 0;
                if (!_success)
                {
                    _error = Open(_status);
                    return { _handle, _error };
                }

                _handle = Handle(_file);

            #endif

            return { _handle, _error };
        }
        error::Result<void, Close> close(const Handle _file)
        {
            Close _error = Close::SUCCESS;

            #if CMN_SYS_OS_LIN

                i64 _status = lin::close(_file);

                b08 _success = u64(_status) < -4095ul;
                if (!_success)
                {
                    _error = Close(-_status);
                    return { _error };
                }

            #elif CMN_SYS_OS_MAC

                i64 _status = mac::sys_close(_file);

                b08 _success = _status >= 0;
                if (!_success)
                {
                    _error = Close(-_status);
                    return { _error };
                }

            #elif CMN_SYS_OS_WIN

                HANDLE   _handle = HANDLE(_file);
                NTSTATUS _status = win::NtClose(_handle);

                bool _success = _status >= 0;
                if (!_success)
                {
                    _error = Close(_status);
                    return { _error };
                }

            #endif

            return { _error };
        }

        /// Copies up to a specified amount of bytes from the _file starting from _offset, and returns the amount of copied bytes.
        /// Upon error, a length of 0 is returned and _outputBuffer is untouched.
        error::Result<s64   , Read   > read   (const Handle _file, c08 * _outputBuffer, const s64 _capacity, const s64 _offset);
        /// Writes a specified amount of bytes into the _file starting from _offset.
        /// Upon error, will the file be guaranteed not written to on each OS?
        error::Result<void  , Write  > write  (const Handle _file, const c08 * _inputBuffer, const s64 _length, const s64 _offset);
    }
    namespace dir
    {
        /// Creates and opens a directory at a given path, and returns the handle.
        /// Overwrites the directory if one already exists.
        /// Upon error, a null handle is returned.
        error::Result<Handle, Create > create (const c08 * _path, const s64 _length);
        /// Removes a directory at a given path.
        error::Result<void  , Remove > remove (const c08 * _path, const s64 _length);
        /// Opens a directory at a given path, and returns the handle.
        /// Upon error, a null handle is returned.
        error::Result<Handle, Open   > open   (const c08 * _path, const s64 _length);
        /// Closes a directory from a given handle.
        error::Result<void  , Close  > close  (const Handle _file);

        /// TODO: Unsure about how to do this yet, implement when decided lol.
        error::Result<s64   , Entries> entries();
    }
}