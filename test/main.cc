#include "abi/entry.hh"
#include "dbg/print.hh"
#include "syscall/mac/call.hh"
#include "syscall/mac/type.hh"
#include "syscall/uni/io.hh"

c08 buffer[4096];

bool cwd()
{
    cmn::error::Result<s64, cmn::syscall::uni::io::Cwd> _invalid = cmn::syscall::uni::io::cwd(buffer, 0   );
    cmn::error::Result<s64, cmn::syscall::uni::io::Cwd> _correct = cmn::syscall::uni::io::cwd(buffer, 1024);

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
    s64 _length = cmn::syscall::uni::io::cwd(buffer, 1024).value;

    cmn::error::Result<cmn::syscall::uni::io::Info, cmn::syscall::uni::io::Query> _dir  = cmn::syscall::uni::io::query(buffer, _length);

    c08 _buffer[] = "/file.txt";
    for (s64 _i = 0; _i < sizeof(_buffer); ++_i)
    {
        buffer[_length + _i] = _buffer[_i];
    }
    cmn::error::Result<cmn::syscall::uni::io::Info, cmn::syscall::uni::io::Query> _file = cmn::syscall::uni::io::query(buffer, _length + sizeof(_buffer) - 1);

    bool _success =
        _dir .status.code == cmn::syscall::uni::io::Query::SUCCESS && _dir .value.type == cmn::syscall::uni::io::Type::DIRECTORY &&
        _file.status.code == cmn::syscall::uni::io::Query::SUCCESS && _file.value.type == cmn::syscall::uni::io::Type::FILE;


    PRINT
    (
        _dir.status.code           ,
        _dir.value.type            ,
        _dir.value.length          ,
        _dir.value.allocated       ,
        _dir.value.linkCount       ,
        _dir.value.id              ,
        _dir.value.filesystemID    ,
        _dir.value.created .seconds, _dir.value.created .nanoseconds,
        _dir.value.accessed.seconds, _dir.value.accessed.nanoseconds,
        _dir.value.edited  .seconds, _dir.value.edited  .nanoseconds,
        _dir.value.updated .seconds, _dir.value.updated .nanoseconds,
    );

    PRINT
    (
        _file.status.code           ,
        _file.value.type            ,
        _file.value.length          ,
        _file.value.allocated       ,
        _file.value.linkCount       ,
        _file.value.id              ,
        _file.value.filesystemID    ,
        _file.value.created .seconds, _file.value.created .nanoseconds,
        _file.value.accessed.seconds, _file.value.accessed.nanoseconds,
        _file.value.edited  .seconds, _file.value.edited  .nanoseconds,
        _file.value.updated .seconds, _file.value.updated .nanoseconds,
    );

    return _success;
}

i32 main(const i32, const c08**)
{
    // cmn::syscall::uni::terminal::print("A\n", 2);
    // cmn::syscall::uni::io::cwd(buffer, 1024);

    PRINT("bruh");
    dbg::print("\033[1m", "/home/timmy/code/common/test/main.cc", ":", u32(80), "\033[22m", "\n");
    dbg::print("  ", "\"bruh\"", ": ", ("bruh"), "\n");
    cmn::syscall::uni::terminal::print("X", 1);
    cmn::syscall::uni::terminal::print("Y", 1);
    cmn::syscall::uni::terminal::print("X", 1);
    cmn::syscall::uni::terminal::print("X", 1);
    cmn::syscall::uni::terminal::print("X", 1);
    cmn::syscall::uni::terminal::print("X", 1);
    cmn::syscall::mac::write(1, user_addr_t("Z"), 1);
    cmn::syscall::mac::write(1, user_addr_t("Z"), 1);
    cmn::syscall::mac::write(1, user_addr_t("Z"), 1);
    cmn::syscall::mac::write(1, user_addr_t("Z"), 1);

    // PRINT(cwd());
    // Note that `query` will not work with wine because it doesn't implement quite a few NT functions,
    // therefore, it's likely that wine will not be supported for the rest of the project.
    // PRINT(query()); // TODO: Returned type seems broken, file/directory is same.

    return 0;
}