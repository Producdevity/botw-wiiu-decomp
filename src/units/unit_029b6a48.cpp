#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029b636c(void* p) { return false; }

extern "C" bool fn_029b6374(void* p) { return false; }

extern "C" bool fn_029b6380(void* p) { return true; }

extern "C" void fn_029b6458(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char data_1017aeb4[];

extern "C" unsigned char data_1017aec8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff740(void*, void*, const SafeString*);

extern "C" void fn_030ff810(void*, void*, const SafeString*);

extern "C" void fn_029b6968(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017aeb4;
        fn_030ff740(self, (char*)self + 24, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017aec8;
    }
    fn_030ff810(self, (char*)self + 20, &key);
}

extern "C" unsigned data_104f6bd4;

extern "C" float data_104f6bd8;

extern "C" float data_104f6bdc;

extern "C" unsigned data_104f6be0;

extern "C" const float data_1017aedc;

extern "C" const float data_1017aee0;

extern "C" void fn_029b6a48() {
    data_104f6bd4 = 0;
    data_104f6bd8 = data_1017aedc;
    data_104f6bdc = data_1017aee0;
    data_104f6be0 = 0x8004efu;
}
