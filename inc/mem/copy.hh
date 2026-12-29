#pragma once
#include "type/alias.hh"

namespace cmn::mem
{
    void * copy(void * _to, const void * _from, s64 _length);
}