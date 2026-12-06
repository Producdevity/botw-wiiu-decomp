#include "botw/teardown.h"
#include "botw/zeroed_pair.h"

extern "C" void fn_032bd200(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_032bd214(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void fn_030bb668(void* state);

extern "C" void fn_030bb69c(void* state);

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_032bd490(int address) {
    unsigned char* self = reinterpret_cast<unsigned char*>(address);
    void* state = self + 0x24;
    fn_030bb668(state);
    fn_0378da14(self);
    fn_030bb69c(state);
}

extern "C" unsigned data_1054d1d0;

extern "C" float data_1054d1d4;

extern "C" float data_1054d1d8;

extern "C" unsigned data_1054d1dc;

extern "C" const float data_102a6d24;

extern "C" const float data_102a6d28;

extern "C" void fn_032bd6dc() {
    data_1054d1d0 = 0;
    data_1054d1d4 = data_102a6d24;
    data_1054d1d8 = data_102a6d28;
    data_1054d1dc = 0x8004efu;
}
