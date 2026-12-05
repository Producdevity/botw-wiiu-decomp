#include "botw/proc_accessor.h"
#include "botw/teardown.h"

extern "C" void fn_031276a4(ProcAccessor* accessor);

extern "C" void fn_0312776c(ProcAccessor* accessor, unsigned flags) {
    if (accessor) {
        fn_031276a4(accessor);
        if (flags & 1)
            fn_0308e6d0(accessor);
    }
}

extern "C" unsigned data_1054b2dc;

extern "C" float data_1054b2e0;

extern "C" float data_1054b2e4;

extern "C" unsigned data_1054b2e8;

extern "C" const float data_102843fc;

extern "C" const float data_10284400;

extern "C" void fn_0312a264() {
    data_1054b2dc = 0;
    data_1054b2e0 = data_102843fc;
    data_1054b2e4 = data_10284400;
    data_1054b2e8 = 0x8004efu;
}
