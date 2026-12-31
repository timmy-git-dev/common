# common
A replacement for the entire standard library chain; c & c++ standard libraries, libc, CRT and the c++ runtime.

---

This is currently a WIP, however, assuming you clone from a "valid" commit that successfully compiles, you can test it out! (Note that my current commits are quite unorganized and thus many may not compile at all.)

---

### Requirements:
#### Architecture:
- `x86-64` / 64-bit intel.
- `aarch64` / 64-bit ARM.

#### OS:
- `Windows`, theoretically, any version above & including Windows NT, so long as it's 64-bit.
- `Mac`.
- `Linux`, any default-syscall supporting distro should work.

#### Compiler:
- `clang++`, in order to compile for all systems.
- `g++`, may will likely work with tinkering, but currently unsupported.

---

### Building:
As of right now, there is no clean way to simply compile this alongside your project. You can likely use your own custom cmake build script in order to compile this with your project as if it's the standard library, but as of right now, there's a `test/` directory, which may contain `*.cc` files that will be compiled and linked using the `inc/` and `src/` directories. That said, there's also currently no reason to use the project as there is still very little functionality available.
#### Steps:
**1.** Clone and enter the project:
```bash
git clone git@github.com:timmy-git-dev/common.git
cd common
```
**2.** Build and run the project for your current system, and to create the `.clangd` file for syntax highlighting if you desire, build for your respective platform:
```bash
./build/lin.sh x86_64-pc-linux-gnu      # linux   x86-64
./build/lin.sh aarch64-pc-linux-gnu     # linux   aarch64
./build/mac.sh x86_64-apple-darwin      # mac     x86-64
./build/mac.sh arm64-apple-darwin       # mac     aarch64
./build/win.ps1 x86_64-w64-windows-gnu  # windows x86-64
./build/win.ps1 aarch64-w64-windows-gnu # windows aarch64
```
Alternatively, if you are on `x86-64` and builing on a bash-shell, the current `run.sh` command can be used with the following flags to simplify the above:
```bash
./run.sh [OS] # OS: (lin | mac | win)
```
**3.** Assuming it successfully built, the executable file will be located at `bin/common.exe`, and it will be run automatically if using any of the scripts.