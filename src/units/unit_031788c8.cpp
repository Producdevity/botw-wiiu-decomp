#include "botw/proc_accessor.h"
#include "botw/teardown.h"

extern "C" void fn_03178174(ProcAccessor* accessor);

extern "C" void fn_0317821c(ProcAccessor* accessor, unsigned flags) {
    if (accessor) {
        fn_03178174(accessor);
        if (flags & 1)
            fn_0308e6d0(accessor);
    }
}

struct Opaque_03178318 {
    unsigned int count;
    unsigned int capacity;
    void** items;
};

extern "C" void* fn_03178318(const Opaque_03178318* array, unsigned int index) {
    if (index < array->count)
        return array->items[index];
    return 0;
}

extern "C" unsigned data_1054b758;

extern "C" float data_1054b75c;

extern "C" float data_1054b760;

extern "C" unsigned data_1054b764;

extern "C" const float data_1028b0e4;

extern "C" const float data_1028b0e8;

extern "C" void fn_031788c8() {
    data_1054b758 = 0;
    data_1054b75c = data_1028b0e4;
    data_1054b760 = data_1028b0e8;
    data_1054b764 = 0x8004efu;
}
