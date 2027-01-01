#pragma once
#include "error/result.hh"
#include "syscall/uni/io-error.hh"
#include "syscall/uni/io-type.hh"

namespace cmn::syscall::uni::io
{
    /// Copies the current working directory into `_outputBuffer` and returns the length.
    cmn::error::Result<s64 , Cwd  > cwd  (c08 * _outputBuffer, const s64 _capacity);
    /// Obtains information on a given filesystem-object given it's string-path.
    cmn::error::Result<Info, Query> query(const c08 * _path, const s64 _length);
    /// Obtains information on a given filesystem-object given it's handle.
    cmn::error::Result<Info, Query> query(const Handle _object); // TODO: Might provide more info than query-by-path?

    namespace file
    {
        /// Creates and opens a file at a given path, and returns the handle.
        /// Overwrites the file if one already exists.
        /// Upon error, a null handle is returned.
        cmn::error::Result<Handle, Create > create (const c08 * _path, const s64 _length, const Permissions _permissions);
        /// Removes a file at a given path.
        cmn::error::Result<void  , Remove > remove (const c08 * _path, const s64 _length);
        /// Opens a file at a given path, and returns the handle.
        /// Upon error, a null handle is returned.
        cmn::error::Result<Handle, Open   > open   (const c08 * _path, const s64 _length, const Permission  _permission );
        /// Closes a file from a given handle.
        cmn::error::Result<void  , Close  > close  (const Handle _file);

        /// Copies up to a specified amount of bytes from the _file starting from _offset, and returns the amount of copied bytes.
        /// Upon error, a length of 0 is returned and _outputBuffer is untouched.
        cmn::error::Result<s64   , Read   > read   (const Handle _file, c08 * _outputBuffer, const s64 _capacity, const s64 _offset);
        /// Writes a specified amount of bytes into the _file starting from _offset.
        /// Upon error, will the file be guaranteed not written to on each OS?
        cmn::error::Result<void  , Write  > write  (const Handle _file, const c08 * _inputBuffer, const s64 _length, const s64 _offset);
    }
    namespace dir
    {
        /// Creates and opens a directory at a given path, and returns the handle.
        /// Overwrites the directory if one already exists.
        /// Upon error, a null handle is returned.
        cmn::error::Result<Handle, Create > create (const c08 * _path, const s64 _length);
        /// Removes a directory at a given path.
        cmn::error::Result<void  , Remove > remove (const c08 * _path, const s64 _length);
        /// Opens a directory at a given path, and returns the handle.
        /// Upon error, a null handle is returned.
        cmn::error::Result<Handle, Open   > open   (const c08 * _path, const s64 _length);
        /// Closes a directory from a given handle.
        cmn::error::Result<void  , Close  > close  (const Handle _file);

        /// TODO: Unsure about how to do this yet, implement when decided lol.
        cmn::error::Result<s64   , Entries> entries();
    }
}