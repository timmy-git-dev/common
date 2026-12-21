#include "sys/platform/os.hh"

#if CMN_SYS_OS_MAC

#include "sys/platform/arch.hh"
#include "syscall/mac/func.hh"

namespace cmn::syscall::mac
{
    long syscall(long _id, long _arg0, long _arg1, long _arg2, long _arg3, long _arg4, long _arg5, long _arg6, long _arg7)
    {
        #if CMN_SYS_ARCH_ARM64

            volatile register long x16 __asm__("x16") = _id;
            volatile register long x0  __asm__("x0" ) = _arg0;
            volatile register long x1  __asm__("x1" ) = _arg1;
            volatile register long x2  __asm__("x2" ) = _arg2;
            volatile register long x3  __asm__("x3" ) = _arg3;
            volatile register long x4  __asm__("x4" ) = _arg4;
            volatile register long x5  __asm__("x5" ) = _arg5;

            asm volatile
            (
                "svc #0x80\n\t"
                "b.cc 1f\n\t"
                "neg x0, x0\n\t"
                "1:"
                : "+r"(x0)
                : "r"(x16),
                  "r"(x1),
                  "r"(x2),
                  "r"(x3),
                  "r"(x4),
                  "r"(x5)
                : "cc", "memory"
            );

            return x0;

        #elif CMN_SYS_ARCH_X64

            _id |= 0x2000000;

            volatile register long r10 asm("r10") = _arg3;
            volatile register long r8  asm("r8")  = _arg4;
            volatile register long r9  asm("r9")  = _arg5;

            asm volatile
            (
                "syscall\n\t"
                "jnc 1f\n\t"
                "neg %%rax\n\t"
                "1:"
                : "+a"(_id)
                : "D"(_arg0),
                  "S"(_arg1),
                  "d"(_arg2),
                  "r"(r10),
                  "r"(r8),
                  "r"(r9)
                : "rcx", "r11", "cc", "memory"
            );

            return _id;

        #endif
    }
}

#endif