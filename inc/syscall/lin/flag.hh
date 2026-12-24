#pragma once

namespace cmn::syscall::lin
{
    #define PROT_READ               0x1
    #define PROT_WRITE              0x2
    #define PROT_EXEC               0x4
    #define PROT_SEM                0x8
    #define PROT_NONE               0x0
    #define PROT_GROWSDOWN          0x01000000
    #define PROT_GROWSUP            0x02000000

    #define MAP_FILE                0
    #define MAP_TYPE                0x0f
    #define MAP_SHARED              0x01
    #define MAP_PRIVATE             0x02
    #define MAP_SHARED_VALIDATE     0x03
    #define MAP_FIXED               0x10
    #define MAP_ANONYMOUS           0x20
    #define MAP_GROWSDOWN           0x0100
    #define MAP_DENYWRITE           0x0800
    #define MAP_EXECUTABLE          0x1000
    #define MAP_LOCKED              0x2000
    #define MAP_NORESERVE           0x4000
    #define MAP_POPULATE            0x8000
    #define MAP_NONBLOCK            0x10000
    #define MAP_STACK               0x20000
    #define MAP_HUGETLB             0x40000
    #define MAP_SYNC                0x80000
    #define MAP_FIXED_NOREPLACE     0x100000
    #define MAP_UNINITIALIZED       0x4000000

    #define MLOCK_ONFAULT           0x01

    #define MS_ASYNC                1
    #define MS_INVALIDATE           2
    #define MS_SYNC                 4

    #define MADV_NORMAL             0
    #define MADV_RANDOM             1
    #define MADV_SEQUENTIAL         2
    #define MADV_WILLNEED           3
    #define MADV_DONTNEED           4
    #define MADV_FREE               8
    #define MADV_REMOVE             9
    #define MADV_DONTFORK           10
    #define MADV_DOFORK             11
    #define MADV_HWPOISON           100
    #define MADV_SOFT_OFFLINE       101
    #define MADV_MERGEABLE          12
    #define MADV_UNMERGEABLE        13
    #define MADV_HUGEPAGE           14
    #define MADV_NOHUGEPAGE         15
    #define MADV_DONTDUMP           16
    #define MADV_DODUMP             17
    #define MADV_WIPEONFORK         18
    #define MADV_KEEPONFORK         19
    #define MADV_COLD               20
    #define MADV_PAGEOUT            21
    #define MADV_POPULATE_READ      22
    #define MADV_POPULATE_WRITE     23
    #define MADV_DONTNEED_LOCKED    24
    #define MADV_COLLAPSE           25
    #define MADV_GUARD_INSTALL      102
    #define MADV_GUARD_REMOVE       103

    #define PKEY_UNRESTRICTED       0x0
    #define PKEY_DISABLE_ACCESS     0x1
    #define PKEY_DISABLE_WRITE      0x2
    #define PKEY_ACCESS_MASK        (PKEY_DISABLE_ACCESS | PKEY_DISABLE_WRITE)

    #define S_IFMT                  00170000
    #define S_IFSOCK                0140000
    #define S_IFLNK                 0120000
    #define S_IFREG                 0100000
    #define S_IFBLK                 0060000
    #define S_IFDIR                 0040000
    #define S_IFCHR                 0020000
    #define S_IFIFO                 0010000
    #define S_ISUID                 0004000
    #define S_ISGID                 0002000
    #define S_ISVTX                 0001000

    #define S_ISLNK(m)              (((m) & S_IFMT) == S_IFLNK)
    #define S_ISREG(m)              (((m) & S_IFMT) == S_IFREG)
    #define S_ISDIR(m)              (((m) & S_IFMT) == S_IFDIR)
    #define S_ISCHR(m)              (((m) & S_IFMT) == S_IFCHR)
    #define S_ISBLK(m)              (((m) & S_IFMT) == S_IFBLK)
    #define S_ISFIFO(m)             (((m) & S_IFMT) == S_IFIFO)
    #define S_ISSOCK(m)             (((m) & S_IFMT) == S_IFSOCK)

    #define S_IRWXU                 00700
    #define S_IRUSR                 00400
    #define S_IWUSR                 00200
    #define S_IXUSR                 00100

    #define S_IRWXG                 00070
    #define S_IRGRP                 00040
    #define S_IWGRP                 00020
    #define S_IXGRP                 00010

    #define S_IRWXO                 00007
    #define S_IROTH                 00004
    #define S_IWOTH                 00002
    #define S_IXOTH                 00001

    #define STATX_TYPE              0x00000001U
    #define STATX_MODE              0x00000002U
    #define STATX_NLINK             0x00000004U
    #define STATX_UID               0x00000008U
    #define STATX_GID               0x00000010U
    #define STATX_ATIME             0x00000020U
    #define STATX_MTIME             0x00000040U
    #define STATX_CTIME             0x00000080U
    #define STATX_INO               0x00000100U
    #define STATX_SIZE              0x00000200U
    #define STATX_BLOCKS            0x00000400U
    #define STATX_BASIC_STATS       0x000007ffU
    #define STATX_BTIME             0x00000800U
    #define STATX_MNT_ID            0x00001000U
    #define STATX_DIOALIGN          0x00002000U
    #define STATX_MNT_ID_UNIQUE     0x00004000U
    #define STATX_SUBVOL            0x00008000U
    #define STATX_WRITE_ATOMIC      0x00010000U
    #define STATX_DIO_READ_ALIGN    0x00020000U

    #define O_ACCMODE               3
    #define O_RDONLY                0
    #define O_WRONLY                (1 << 0)
    #define O_RDWR                  (1 << 1)
    #define O_CREAT                 (1 << 6)
    #define O_EXCL                  (1 << 7)
    #define O_NOCTTY                (1 << 8)
    #define O_TRUNC                 (1 << 9)
    #define O_APPEND                (1 << 10)
    #define O_NONBLOCK              (1 << 11)
    #define O_DSYNC                 (1 << 12)
    #define FASYNC                  (1 << 13)
    #define O_DIRECT                (1 << 14)
    #define O_LARGEFILE             (1 << 15)
    #define O_DIRECTORY             (1 << 16)
    #define O_NOFOLLOW              (1 << 17)
    #define O_NOATIME               (1 << 18)
    #define O_CLOEXEC               (1 << 19)
    #define __O_SYNC                (1 << 20)
    #define O_SYNC                  (__O_SYNC|O_DSYNC)
    #define O_PATH                  (1 << 21)
    #define __O_TMPFILE             (1 << 22)
    #define O_TMPFILE               (__O_TMPFILE | O_DIRECTORY)
    #define O_EMPTYPATH             (1 << 26)
    #define O_NDELAY                O_NONBLOCK

    #define F_RDLCK                 0
    #define F_WRLCK                 1
    #define F_UNLCK                 2
    #define F_EXLCK                 4
    #define F_SHLCK                 8

    #define LOCK_SH                 1
    #define LOCK_EX                 2
    #define LOCK_NB                 4
    #define LOCK_UN                 8

    #define LOCK_MAND               32
    #define LOCK_READ               64
    #define LOCK_WRITE              128
    #define LOCK_RW                 192

    #define F_LINUX_SPECIFIC_BASE   1024

    #define F_SETLEASE              (F_LINUX_SPECIFIC_BASE + 0)
    #define F_GETLEASE              (F_LINUX_SPECIFIC_BASE + 1)
    #define F_NOTIFY                (F_LINUX_SPECIFIC_BASE + 2)
    #define F_DUPFD_QUERY           (F_LINUX_SPECIFIC_BASE + 3)
    #define F_CREATED_QUERY         (F_LINUX_SPECIFIC_BASE + 4)
    #define F_CANCELLK              (F_LINUX_SPECIFIC_BASE + 5)
    #define F_DUPFD_CLOEXEC         (F_LINUX_SPECIFIC_BASE + 6)
    #define F_SETPIPE_SZ            (F_LINUX_SPECIFIC_BASE + 7)
    #define F_GETPIPE_SZ            (F_LINUX_SPECIFIC_BASE + 8)
    #define F_ADD_SEALS             (F_LINUX_SPECIFIC_BASE + 9)
    #define F_GET_SEALS             (F_LINUX_SPECIFIC_BASE + 10)
    #define F_SEAL_SEAL             0x0001
    #define F_SEAL_SHRINK           0x0002
    #define F_SEAL_GROW             0x0004
    #define F_SEAL_WRITE            0x0008
    #define F_SEAL_FUTURE_WRITE     0x0010
    #define F_SEAL_EXEC             0x0020
    #define F_GET_RW_HINT           (F_LINUX_SPECIFIC_BASE + 11)
    #define F_SET_RW_HINT           (F_LINUX_SPECIFIC_BASE + 12)
    #define F_GET_FILE_RW_HINT      (F_LINUX_SPECIFIC_BASE + 13)
    #define F_SET_FILE_RW_HINT      (F_LINUX_SPECIFIC_BASE + 14)
    #define F_GETDELEG              (F_LINUX_SPECIFIC_BASE + 15)
    #define F_SETDELEG              (F_LINUX_SPECIFIC_BASE + 16)
    #define F_DUPFD                 0
    #define F_GETFD                 1
    #define F_SETFD                 2
    #define F_GETFL                 3
    #define F_SETFL                 4
    #define F_GETLK                 5
    #define F_SETLK                 6
    #define F_SETLKW                7
    #define F_SETOWN                8
    #define F_GETOWN                9
    #define F_SETSIG                10
    #define F_GETSIG                11
    #define F_SETOWN_EX             15
    #define F_GETOWN_EX             16
    #define F_GETOWNER_UIDS         17
    #define F_OFD_GETLK             36
    #define F_OFD_SETLK             37
    #define F_OFD_SETLKW            38
    #define F_OWNER_TID             0
    #define F_OWNER_PID             1
    #define F_OWNER_PGRP            2

    #define RWH_WRITE_LIFE_NOT_SET  0
    #define RWH_WRITE_LIFE_NONE     1
    #define RWH_WRITE_LIFE_SHORT    2
    #define RWH_WRITE_LIFE_MEDIUM   3
    #define RWH_WRITE_LIFE_LONG     4
    #define RWH_WRITE_LIFE_EXTREME  5
    #define RWF_WRITE_LIFE_NOT_SET  RWH_WRITE_LIFE_NOT_SET

    #define DN_ACCESS               0x00000001
    #define DN_MODIFY               0x00000002
    #define DN_CREATE               0x00000004
    #define DN_DELETE               0x00000008
    #define DN_RENAME               0x00000010
    #define DN_ATTRIB               0x00000020
    #define DN_MULTISHOT            0x80000000

    #define PIDFD_SELF_THREAD       -10000
    #define PIDFD_SELF_THREAD_GROUP -10001

    #define FD_CLOEXEC              1
    #define FD_PIDFS_ROOT           -10002
    #define FD_NSFS_ROOT            -10003
    #define FD_FAILFS_ROOT          -10004
    #define FD_INVALID              -10009

    #define AT_FDCWD                -100
    #define AT_SYMLINK_NOFOLLOW     0x100
    #define AT_SYMLINK_FOLLOW       0x400
    #define AT_NO_AUTOMOUNT         0x800
    #define AT_EMPTY_PATH           0x1000
    #define AT_STATX_SYNC_TYPE      0x6000
    #define AT_STATX_SYNC_AS_STAT   0x0000
    #define AT_STATX_FORCE_SYNC     0x2000
    #define AT_STATX_DONT_SYNC      0x4000
    #define AT_RECURSIVE            0x8000
    #define AT_RENAME_NOREPLACE     0x0001
    #define AT_RENAME_EXCHANGE      0x0002
    #define AT_RENAME_WHITEOUT      0x0004
    #define AT_EACCESS              0x200
    #define AT_REMOVEDIR            0x200
    #define AT_HANDLE_FID           0x200
    #define AT_HANDLE_MNT_ID_UNIQUE 0x001
    #define AT_HANDLE_CONNECTABLE   0x002
    #define AT_EXECVE_CHECK         0x10000
}