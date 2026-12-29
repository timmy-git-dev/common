#pragma once

namespace cmn::syscall::win
{
    #define FILE_WRITE_DATA              0x0002
    #define SYNCHRONIZE                  0x00100000

    #define OBJ_CASE_INSENSITIVE         0x40
    #define FILE_ATTRIBUTE_NORMAL        0x80
    #define FILE_SHARE_READ              0x01
    #define FILE_SHARE_WRITE             0x02
    #define FILE_OVERWRITE_IF            0x05
    #define FILE_NON_DIRECTORY_FILE      0x40
    #define FILE_SYNCHRONOUS_IO_NONALERT 0x20
}