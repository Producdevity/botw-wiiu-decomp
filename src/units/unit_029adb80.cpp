#include "botw/safe_string.h"

extern "C" bool fn_029ad6c8(void* p) { return false; }

extern "C" bool fn_029ad6d0(void* p) { return false; }

extern "C" bool fn_029ad6dc(void* p) { return true; }

extern "C" bool fn_030ff84c(const void*, void*, const void*);

extern "C" unsigned char data_101788e0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029ad90c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101788e0;
    }
    fn_030ff84c(self, (char*)self + 40, &key);
}

extern "C" unsigned data_104f6270;

extern "C" float data_104f6274;

extern "C" float data_104f6278;

extern "C" unsigned data_104f627c;

extern "C" const float data_101788f4;

extern "C" const float data_101788f8;

extern "C" void fn_029adb80() {
    data_104f6270 = 0;
    data_104f6274 = data_101788f4;
    data_104f6278 = data_101788f8;
    data_104f627c = 0x8004efu;
}
