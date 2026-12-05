#include "botw/safe_string.h"

extern "C" bool fn_029d2ed0(void* p) { return false; }

extern "C" bool fn_029d2ed8(void* p) { return false; }

extern "C" bool fn_029d2ee4(void* p) { return true; }

extern "C" unsigned char data_101802b0[];

extern "C" unsigned char data_10180298[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029d4d34(void*);

extern "C" void fn_030ff810(void*, void*, const SafeString*);

extern "C" void fn_029d30a0(void* self) {
    SafeString key;
    if (true) {
        fn_029d4d34(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101802b0;
        fn_030ff810(self, (char*)self + 24, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10180298;
    }
    fn_030ff810(self, (char*)self + 28, &key);
}

extern "C" unsigned data_104f9a08;

extern "C" float data_104f9a0c;

extern "C" float data_104f9a10;

extern "C" unsigned data_104f9a14;

extern "C" const float data_101802cc;

extern "C" const float data_101802d0;

extern "C" void fn_029d311c() {
    data_104f9a08 = 0;
    data_104f9a0c = data_101802cc;
    data_104f9a10 = data_101802d0;
    data_104f9a14 = 0x8004efu;
}
