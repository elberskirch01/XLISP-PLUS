# XLISP-PLUS modified for 64bit pointers

This XLISP-PLUS is forked from blakemcbride/XLISP-PLUS.

The home for this GitHub release is [https://github.com/elberskirch01/XLISP-PLUS](https://github.com/elberskirch01/XLISP-PLUS)

The home for the original GitHub release is [https://github.com/blakemcbride/XLISP-PLUS](https://github.com/blakemcbride/XLISP-PLUS)

## Modifications

The following issues are modified:
xf-fixnum of Fixnum node is extended to "long long" (64bit),
so that it can host 64bit pointer values.
Some local variables are initialized, so that compile warnings
of type
"Variable may be used uninitialized." vanished.
Some multiple evaluations of JMAC macros as actual parameters of
a function are moved in front of
the function call, to avoid warnings of the form
"Undefined sequence oof operations.".
The new getxlptrt() and cvxlptrt() are introduced to enable 
64bit conversion between XLPTYPE (void *) and Fixnum node 
(internal value type FIXTYPE64).
In xlsys.c the usage of real_tick_count() for random  generator
is enclosed in preprocessor scope TIMES.

In the new Makefiles the following preprocessor defines are used:
XLPTR64: prepares code for handling of 64bit pointers.
XLIFIX64: prepares code to define xf_fixnum as FIXTYPE64 (long long) in Fixnum node.
XLWIN64: prepares code in win32stu.c to use new 64bit versions of Windows API.
XLSTDIO: Terminal IO is done only via stdio (no tty or GUI).
XLADAPT64CFG: A string describing used Makefile.
OSIONOTDIRECT: IO functions are called via OS function rather than by OS macro.
OSIODBG: Print debug output of OS IO *_LOG functions.

New in code:
GetFixnum(): retrieves FIXTYPE (32bit) from 64bit xf_fixnum after range check.
XLPTYPE: provides intermediate type to set a 64bit pointer to or to get a 64bit pointer from Fixnum node.
getxlptrt(): gets pointer from Fixnum node.
cvxlptrt(): converts a pointer to a Fixnum node.
AFMTTYPE: Type in printf like calls corresponding to AFMT.
   It replaces usage of OFFTYPE at that situation.
MAXOFFTYPE: The maximum value of OFFTYPE. It is mostly defined as ULONG_MAX.   

The OFFTYPE in dlimage.c and xlimage.c is still 32bit (unsigned int).
Since OFFTYPE is a counter of nodes corresponding to the node pointers,
A nstruct ode requires at 64bit pointers 24 bytes.
2^32-1 would require for 64bit 96 GB of memory. Hence 32bit OFFTYPE is sufficient.
Therefore 64bit created images are compatible with 32bit created images.


Remaining issues

The Windows xlisp.exe created by makevswin32 with VS2022 X64_X86 Cross Tools doesn't start-up.
Same holds for makevswin64 with VS2022/26 X64 Native Tools.

Executable xlisp created with makelx64 seems to work fine.
Executable xlisp created with makelx64stdio seems to work fine with reduced tty features.
Executable xlisp.exe created with makevs32stdio or makevs64stdio seems to work fine in console without gGUI, but restore images crashes.
Saving an image works after moving osaopen from vsstdio.c to new xlfiltab.c.
Including windows.h makes trouble with respect to global variable filetable.
The CMakeLists.txt are intended currently only for building *.sln for MS Visual Studio.


See also the original README.

Ralf Elberskirch
