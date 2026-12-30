#include "mem/copy.hh"
#include "type/cast.hh"

template <u64 _LENGTH>
constexpr inline void cpy(u08 * _a, const u08 * _b)
{
    for (s64 _i = 0; _i < _LENGTH; ++_i)
    {
        _a[_i] = _b[_i];
    }
}
extern "C"
{
    void * memcpy(void * _to, const void * _from, s64 _length) noexcept
    {
        if (_length == 0) { return _to; }

              u08 * _a = cast_bits<      u08 *>(_to  );
        const u08 * _b = cast_bits<const u08 *>(_from);

        switch (_length & 0b1111)
        {
            case   0: { _length -= 16; cpy<16>(_a, _b); _a += 16; _b += 16; break; }
            case   1: { _length -=  1; cpy< 1>(_a, _b); _a +=  1; _b +=  1; break; }
            case   2: { _length -=  2; cpy< 2>(_a, _b); _a +=  2; _b +=  2; break; }
            case   3: { _length -=  3; cpy< 3>(_a, _b); _a +=  3; _b +=  3; break; }
            case   4: { _length -=  4; cpy< 4>(_a, _b); _a +=  4; _b +=  4; break; }
            case   5: { _length -=  5; cpy< 5>(_a, _b); _a +=  5; _b +=  5; break; }
            case   6: { _length -=  6; cpy< 6>(_a, _b); _a +=  6; _b +=  6; break; }
            case   7: { _length -=  7; cpy< 7>(_a, _b); _a +=  7; _b +=  7; break; }
            case   8: { _length -=  8; cpy< 8>(_a, _b); _a +=  8; _b +=  8; break; }
            case   9: { _length -=  9; cpy< 9>(_a, _b); _a +=  9; _b +=  9; break; }
            case  10: { _length -= 10; cpy<10>(_a, _b); _a += 10; _b += 10; break; }
            case  11: { _length -= 11; cpy<11>(_a, _b); _a += 11; _b += 11; break; }
            case  12: { _length -= 12; cpy<12>(_a, _b); _a += 12; _b += 12; break; }
            case  13: { _length -= 13; cpy<13>(_a, _b); _a += 13; _b += 13; break; }
            case  14: { _length -= 14; cpy<14>(_a, _b); _a += 14; _b += 14; break; }
            case  15: { _length -= 15; cpy<15>(_a, _b); _a += 15; _b += 15; break; }
        }

        while (_length > 0)
        {
            _length -= 16;
            cpy<16>(_a, _b);
            _a += 16;
            _b += 16;
        }

        return _to;
    }
}

namespace cmn::mem
{
    void * copy(void * _to, const void * _from, s64 _length)
    {
        return memcpy(_to, _from, _length);
    }
}