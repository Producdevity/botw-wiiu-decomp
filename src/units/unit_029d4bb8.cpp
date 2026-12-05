#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029d4a1c(void* p) { return false; }

extern "C" bool fn_029d4a24(void* p) { return false; }

extern "C" bool fn_029d4a30(void* p) { return true; }

extern "C" void fn_029d4ab8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029d4acc(void* p) { return true; }

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" unsigned char data_10180a9c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029d4b78(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10180a9c;
    }
    fn_030ff7a8(self, (char*)self + 20, &key);
}

extern "C" unsigned data_104f9c24;

extern "C" float data_104f9c28;

extern "C" float data_104f9c2c;

extern "C" unsigned data_104f9c30;

extern "C" const float data_10180aa4;

extern "C" const float data_10180aa8;

extern "C" void fn_029d4bb8() {
    data_104f9c24 = 0;
    data_104f9c28 = data_10180aa4;
    data_104f9c2c = data_10180aa8;
    data_104f9c30 = 0x8004efu;
}
