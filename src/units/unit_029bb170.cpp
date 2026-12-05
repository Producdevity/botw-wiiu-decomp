#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029bab90(void* p) { return false; }

extern "C" bool fn_029bab98(void* p) { return false; }

extern "C" bool fn_029baba4(void* p) { return true; }

extern "C" void fn_029bac2c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char data_1017be88[];

extern "C" unsigned char data_1017be94[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" void fn_029bb0fc(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017be88;
        fn_030ff7a8(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017be94;
    }
    fn_030ff7a8(self, (char*)self + 24, &key);
}

extern "C" unsigned data_104f753c;

extern "C" float data_104f7540;

extern "C" float data_104f7544;

extern "C" unsigned data_104f7548;

extern "C" const float data_1017bea0;

extern "C" const float data_1017bea4;

extern "C" void fn_029bb170() {
    data_104f753c = 0;
    data_104f7540 = data_1017bea0;
    data_104f7544 = data_1017bea4;
    data_104f7548 = 0x8004efu;
}
