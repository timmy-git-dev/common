- Implement the remaining io funcs.
- Clean up the fucs so that they return values through parameters instead and use return value for error handling.
- Fix comments in io.cc to ensure they actually follow their implementation.
- Add proper error codes for each io function.
- Fix utf helpers.
- Fix path helpers.






<!--type:
├─ alias
├─ cast
└─ trait
   ├─ characteristic
   ├─ transform
   ├─ util
   └─ value

    sys
    ├─ platform
    │  ├─ os
    │  ├─ compiler
    │  ├─ arch
    │  ├─ endian
    │  └─ build
    ├─ errno
    ├─ syscall
    │  ├─ raw
    │  └─ numbers
    ├─ abi
    │  ├─ cxx
    │  └─ entry
    ├─ cpu
    │  ├─ features
    │  ├─ fence
    │  └─ time
    └─ memory
       ├─ ops
       ├─ alloc
       └─ layout

    error: type, sys
    ├─ result
    ├─ panic
    ├─ abort
    ├─ debug
    └─ assert
    math: type
    ├─ scalar
    ├─ vec
    ├─ quat
    ├─ mat
    ├─ random
    ├─ noise
    └─ color
    hash: type
    ├─ fnv1a
    └─ wyhash
    time: type, sys
    ├─ duration
    ├─ clock
    ├─ timer
    ├─ sleep
    └─ date
    sync: type, sys
    ├─ atomic
    ├─ thread
    ├─ mutex
    ├─ lock
    ├─ condition
    └─ semaphore
    process: type, sys
    ├─ process
    ├─ env
    ├─ spawn
    ├─ exec
    ├─ exit
    └─ wait
    net: type, sys
    ├─ address
    ├─ endpoint
    ├─ socket
    ├─ poll
    └─ dns

      allocator: type, sys, error
      ├─ arena
      ├─ region
      ├─ pool
      └─ heap

        container: type, allocator
        ├─ span
        ├─ array
        ├─ view
        ├─ text
        ├─ string
        ├─ slice
        ├─ queue
        ├─ stack
        ├─ ring
        ├─ map
        ├─ set
        └─ bitset

          fs: type, sys, container
          ├─ path
          ├─ file
          └─ directory
          io: type, container, fs
          └─ terminal-->