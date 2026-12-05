#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029aded8(void* p) { return false; }

extern "C" bool fn_029adee0(void* p) { return false; }

extern "C" bool fn_029adee8(void* p) { return true; }

extern "C" bool fn_029adf00(void* p) { return true; }

extern "C" void fn_029adf0c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_029ae01c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029ae030(void* p) { return true; }

extern "C" unsigned char data_10178a90[];

extern "C" unsigned char data_10178aa8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff810(void*, void*, const SafeString*);

extern "C" void fn_030ff740(void*, void*, const SafeString*);

extern "C" void fn_029ae52c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10178a90;
        fn_030ff810(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10178aa8;
    }
    fn_030ff740(self, (char*)self + 24, &key);
}

extern "C" unsigned data_104f6290;

extern "C" float data_104f6294;

extern "C" float data_104f6298;

extern "C" unsigned data_104f629c;

extern "C" const float data_10178ab8;

extern "C" const float data_10178abc;

extern "C" void fn_029ae5a0() {
    data_104f6290 = 0;
    data_104f6294 = data_10178ab8;
    data_104f6298 = data_10178abc;
    data_104f629c = 0x8004efu;
}
