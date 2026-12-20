#pragma once

// stdin, stdout and stderr of bicrt.dll for the sources of libjpeg, which
// aren't changed: since VS 2015 stdio.h defines them by __acrt_iob_func,
// which bicrt.dll doesn't export. Included by /FI in the builds linked with
// bicrt.lib, like Python-1.5.2/Include/config.h.
#include <stdio.h>

#if defined(USE_BICRT) && _MSC_VER >= 1400
__declspec(dllimport) char _iob;
#define BICRT_FILE_SIZE 0x20
#define BICRT_IOB(i) ((FILE *)(&_iob + (i * BICRT_FILE_SIZE)))
#undef stdin
#undef stdout
#undef stderr
#define stdin  BICRT_IOB(0)
#define stdout BICRT_IOB(1)
#define stderr BICRT_IOB(2)
#endif
