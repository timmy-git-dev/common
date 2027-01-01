#include "abi/entry.hh"
#include "dbg/print.hh"
#include "mem/copy.hh"
#include "syscall/uni/io-error.hh"
#include "syscall/uni/io-type.hh"
#include "syscall/uni/io.hh"

c08 buffer[4096];

bool cwd()
{
    cmn::error::Result<s64, cmn::syscall::uni::io::Cwd> _invalid = cmn::syscall::uni::io::cwd(buffer, 0   );
    cmn::error::Result<s64, cmn::syscall::uni::io::Cwd> _correct = cmn::syscall::uni::io::cwd(buffer, 4096);

    bool _success =
        _invalid.status.code == cmn::syscall::uni::io::Cwd::SHORT_CAPACITY && _invalid.value != 0 &&
        _correct.status.code == cmn::syscall::uni::io::Cwd::SUCCESS        && _correct.value != 0;

    PRINT
    (
        _invalid.status.code, _invalid.value,
        _correct.status.code, _correct.value
    );

    return _success;
}
bool query()
{
    s64 _length = cmn::syscall::uni::io::cwd(buffer, 4096).value;
    cmn::error::Result<cmn::syscall::uni::io::Info, cmn::syscall::uni::io::Query> _dir  = cmn::syscall::uni::io::query(buffer, _length);

    const c08 _TEMP[] = "/bin/file.txt";
    cmn::mem::copy(buffer + _length, _TEMP, sizeof(_TEMP));
    _length += sizeof(_TEMP) - 1;

    cmn::error::Result<cmn::syscall::uni::io::Info, cmn::syscall::uni::io::Query> _file = cmn::syscall::uni::io::query(buffer, _length);

    bool _success =
        _dir .status.code == cmn::syscall::uni::io::Query::SUCCESS && _dir .value.type == cmn::syscall::uni::io::Type::DIRECTORY &&
        _file.status.code == cmn::syscall::uni::io::Query::SUCCESS && _file.value.type == cmn::syscall::uni::io::Type::FILE;


    PRINT
    (
    u32(_dir.status.code),
        _dir.value.type,
        _dir.value.length,
        _dir.value.allocated,
        _dir.value.linkCount,
        _dir.value.id,
        _dir.value.filesystemID,
        _dir.value.created .seconds, _dir.value.created .nanoseconds,
        _dir.value.accessed.seconds, _dir.value.accessed.nanoseconds,
        _dir.value.edited  .seconds, _dir.value.edited  .nanoseconds,
        _dir.value.updated .seconds, _dir.value.updated .nanoseconds,
    );

    PRINT
    (
    u32(_file.status.code),
        _file.value.type,
        _file.value.length,
        _file.value.allocated,
        _file.value.linkCount,
        _file.value.id,
        _file.value.filesystemID,
        _file.value.created .seconds, _file.value.created .nanoseconds,
        _file.value.accessed.seconds, _file.value.accessed.nanoseconds,
        _file.value.edited  .seconds, _file.value.edited  .nanoseconds,
        _file.value.updated .seconds, _file.value.updated .nanoseconds,
    );

    return _success;
}
bool file_create()
{
    s64 _length = cmn::syscall::uni::io::cwd(buffer, 4096).value;

    const c08 _TEMP[] = "/bin/file.txt";
    cmn::mem::copy(buffer + _length, _TEMP, sizeof(_TEMP));
    _length += sizeof(_TEMP) - 1;

    cmn::syscall::uni::io::Permissions _permissions
    {
        .owner  = cmn::syscall::uni::io::Permission::READ_WRITE_EXECUTE,
        .group  = cmn::syscall::uni::io::Permission::READ_WRITE_EXECUTE,
        .others = cmn::syscall::uni::io::Permission::READ_WRITE_EXECUTE
    };

    cmn::error::Result<cmn::syscall::uni::io::Handle, cmn::syscall::uni::io::file::Create> _result = cmn::syscall::uni::io::file::create(buffer, _length, _permissions);

    bool _success = _result.status.code == cmn::syscall::uni::io::file::Create::SUCCESS;

    PRINT
    (
        u32(_result.status.code),
        _result.value
    );

    return _success;
}
bool file_remove()
{
    s64 _length = cmn::syscall::uni::io::cwd(buffer, 4096).value;

    const c08 _TEMP[] = "/bin/file.txt";
    cmn::mem::copy(buffer + _length, _TEMP, sizeof(_TEMP));
    _length += sizeof(_TEMP) - 1;

    cmn::error::Result<void, cmn::syscall::uni::io::file::Remove> _result = cmn::syscall::uni::io::file::remove(buffer, _length);

    bool _success = _result.status.code == cmn::syscall::uni::io::file::Remove::SUCCESS;

    PRINT
    (
        u32(_result.status.code)
    );

    return _success;
}
cmn::syscall::uni::io::Handle file_open()
{
    s64 _length = cmn::syscall::uni::io::cwd(buffer, 4096).value;

    const c08 _TEMP[] = "/bin/file.txt";
    cmn::mem::copy(buffer + _length, _TEMP, sizeof(_TEMP));
    _length += sizeof(_TEMP) - 1;

    cmn::error::Result<cmn::syscall::uni::io::Handle, cmn::syscall::uni::io::file::Open> _result = cmn::syscall::uni::io::file::open(buffer, _length, cmn::syscall::uni::io::READ_WRITE);

    PRINT
    (
        u32(_result.status.code),
        _result.value
    );

    return _result.value;
}
bool file_close(cmn::syscall::uni::io::Handle _handle)
{
    cmn::error::Result<void, cmn::syscall::uni::io::file::Close> _result = cmn::syscall::uni::io::file::close(_handle);

    bool _success = _result.status.code == cmn::syscall::uni::io::file::Close::SUCCESS;

    PRINT
    (
        u32(_result.status.code)
    );

    return _success;
}

i32 main(const i32, const c08**)
{
    bool _cwd                           = cwd        ();
    bool _fileCreate                    = file_create();
    bool _query                         = query      ();
    cmn::syscall::uni::io::Handle _file = file_open();
    bool _fileOpen                      = _file != 0;
    bool _fileClose                     = file_close(_file);
    bool _fileRemove                    = file_remove();

    PRINT(_cwd       );
    PRINT(_fileCreate);
    PRINT(_query     );
    PRINT(_fileOpen  );
    PRINT(_fileClose );
    PRINT(_fileRemove);

    return 6 -
    (
        _cwd +
        _fileCreate +
        _query +
        _fileOpen +
        _fileClose +
        _fileRemove
    );
}