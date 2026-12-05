#include "botw/teardown.h"

extern "C" bool fn_032dfe30(void* p) { return false; }

extern "C" bool fn_032dfe38(void* p) { return false; }

extern "C" bool fn_032dfe44(void* p) { return true; }

extern "C" void fn_0332cd24(void* object, unsigned flags);

extern "C" void fn_032dfee4(void* object, unsigned flags) {
    teardown::destroy<fn_0332cd24, 0, 0>(object, flags);
}

extern "C" unsigned data_1054d50c;

extern "C" float data_1054d510;

extern "C" float data_1054d514;

extern "C" unsigned data_1054d518;

extern "C" const float data_102ab36c;

extern "C" const float data_102ab370;

extern "C" void fn_032e02f8() {
    data_1054d50c = 0;
    data_1054d510 = data_102ab36c;
    data_1054d514 = data_102ab370;
    data_1054d518 = 0x8004efu;
}
