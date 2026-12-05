#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029cabb4(void* p) { return false; }

extern "C" bool fn_029cabbc(void* p) { return false; }

extern "C" bool fn_029cabc4(void* p) { return true; }

extern "C" void fn_029caa3c(void* object, unsigned flags);

extern "C" void fn_029cac80(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_029caa3c, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void fn_029caa70(void*);

extern "C" void fn_030ff740(void*, void*, const SafeString*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1017eb30;

extern "C" void fn_029cafec(void* object) {
    SafeString sp;

    fn_029caa70(object);
    sp.vtable = &data_10263910;
    sp.string = (const char*)&data_1017eb30;
    fn_030ff740(object, (char*)object + 0x20, &sp);
}

extern "C" unsigned data_104f8940;

extern "C" float data_104f8944;

extern "C" float data_104f8948;

extern "C" unsigned data_104f894c;

extern "C" const float data_1017eb44;

extern "C" const float data_1017eb48;

extern "C" void fn_029cb0c0() {
    data_104f8940 = 0;
    data_104f8944 = data_1017eb44;
    data_104f8948 = data_1017eb48;
    data_104f894c = 0x8004efu;
}
