#pragma once
#include "type/alias.hh"
#include "sys/platform/os.hh"

#if CMN_SYS_OS_LIN
    #include "syscall/lin/flag.hh"
#elif CMN_SYS_OS_MAC
    #include "syscall/mac/flag.hh"
#elif CMN_SYS_OS_WIN
    #include "syscall/win/flag.hh"
#endif

namespace cmn::syscall::uni::io
{
    // TODO: Maybe change this to a struct or something? Or maybe put usings in more places, not sure what kind of practice I should use yet.
    using Handle = s64;

    // TODO: Windows has a LOT of missing/unsupported types, and I don't really want to include any types that aren't supported between machines (or at least similar).
    //       However, windows does support most of them, just harder to find their type and I'm too lazy rn.
    enum class Type
    {
        #if CMN_SYS_OS_LIN

            /// A regular file.
            FILE             = S_IFREG,
            /// A directory/folder.
            DIRECTORY        = S_IFDIR,
            /// A symbolic-link pointing to some other path.
            SYMLINK          = S_IFLNK,

            /// A domain-socket for local communication via filesystem syscalls.
            SOCKET           = S_IFSOCK,

            /// A First-In-First-Out named pipe for inter-process communication.
            FIFO             = S_IFIFO,

            /// A block-device for fixed-size storage/transfer such as /dev/sda.
            BLOCK_DEVICE     = S_IFBLK,
            /// A character-device for communication with hardware like keyboards.
            CHARACTER_DEVICE = S_IFCHR,

            /// Type not supported on linux.
            WHITEOUT         = -1,

        #elif CMN_SYS_OS_MAC

            /// A regular file.
            FILE             = S_IFREG,
            /// A directory/folder.
            DIRECTORY        = S_IFDIR,
            /// A symbolic-link pointing to some other path.
            SYMLINK          = S_IFLNK,

            /// A domain-socket for local communication via filesystem syscalls.
            SOCKET           = S_IFSOCK,

            /// A First-In-First-Out named pipe for inter-process communication.
            FIFO             = S_IFIFO,

            /// A block-device for fixed-size storage/transfer such as /dev/sda.
            BLOCK_DEVICE     = S_IFBLK,
            /// A character-device for communication with hardware like keyboards.
            CHARACTER_DEVICE = S_IFCHR,

            /// A whiteout file, indicating the file has been deleted in a union file system.
            WHITEOUT         = S_IFWHT,

        #elif CMN_SYS_OS_WIN

            /// A regular file.
            FILE             = 0,
            /// A directory/folder.
            DIRECTORY        = 16,
            /// A symbolic-link pointing to some other path.
            SYMLINK          = -1,

            /// A domain-socket for local communication via filesystem syscalls.
            SOCKET           = -1,

            /// A First-In-First-Out named pipe for inter-process communication.
            FIFO             = -1,

            /// A block-device for fixed-size storage/transfer such as /dev/sda.
            BLOCK_DEVICE     = -1,
            /// A character-device for communication with hardware like keyboards.
            CHARACTER_DEVICE = -1,

            /// Type not supported on windows.
            WHITEOUT         = -1,

        #endif
    };

    /// The time for filesystem-objects since an epoch of 0000/00/00-00:00.
    struct Time
    {
        /// The seconds since 0000/00/00-00:00.
        i64 seconds;
        /// The floating-point part of the second, likely between [0, 1e9).
        u64 nanoseconds;
    };

    /// The info of a filesystem-object.
    struct Info
    {
        /// The type; file, directory, etc, of object at the given path.
        Type    type;

        /// The byte-length of the object's contents, such as EOF or symlink pathname length.
        /// Note that other than reporting storage, this likely shouldn't be used as it is unreliable across platforms and filesystems.
        s64     length;
        /// The total bytes allocated to the object storage.
        /// Note that other than reporting storage, this likely shouldn't be used as it is unreliable across platforms and filesystems.
        s64     allocated;

        /// The amount of hard-links pointing to this object.
        s64     linkCount;

        /// Unsure on proper sizes here:
        /// The ID of the object within the filesystem.
        u64     id;
        /// The ID of the filesystem containing the object.
        u64     filesystemID;

        /// The time at which the object was created.
        Time    created;
        /// The most recent time at which the object was accessed.
        Time    accessed;
        /// The most recent time at which the object's contents or entries was modified.
        Time    edited;
        /// The most recent time at which the object's metadata was changed.
        Time    updated;
    };

    /// Permission bits for file-system handles.
    enum Permission : u08
    {
        /// The object cannot be read, written, nor executed.
        NONE    = 0,

        /// The object can be read from.
        READ    = 1 << 2,
        /// The object can be written to.
        WRITE   = 1 << 1,
        /// The object can be executed.
        EXECUTE = 1 << 0,

        /// Combined READ and WRITE bits.
        READ_WRITE         = READ  | WRITE,
        /// Combined READ and EXECUTE bits.
        READ_EXECUTE       = READ  |         EXECUTE,
        /// Combined WRITE and EXECUTE bits.
        WRITE_EXECUTE      =         WRITE | EXECUTE,

        /// Combined READ, WRITE and EXECUTE bits.
        READ_WRITE_EXECUTE = READ  | WRITE | EXECUTE,
    };

    /// Permission bits for invidual users on file-system handles.
    struct Permissions
    {
        /// The permission bits of the current-user/owner of the handle.
        Permission owner;
        /// The permission bits of the object's owning group.
        Permission group;
        /// The permission bits of all other users for the object.
        Permission others;
    };
}