#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029c5cb4(void* p) { return false; }

extern "C" bool fn_029c5cbc(void* p) { return false; }

extern "C" bool fn_029c5cc8(void* p) { return true; }

extern "C" void fn_029c5d48(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029c5d5c(void* p) { return true; }

extern "C" unsigned char data_1017d98c[];

extern "C" unsigned char data_1017d99c[];

extern "C" unsigned char data_1017d9ac[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" void fn_030ff92c(void*, void*, void*);

extern "C" void fn_029c5e88(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1017d99c;
            key.string = (const char*)data_1017d98c;
            key_ref = &key;
            fn_030ff7a8(self, (char*)self + 20, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030ff7a8(self, (char*)self + 24, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017d9ac;
    }
    last_ref = key_ref;
    fn_030ff92c(self, (char*)self + 28, last_ref);
}

extern "C" unsigned data_104f7f68;

extern "C" float data_104f7f6c;

extern "C" float data_104f7f70;

extern "C" unsigned data_104f7f74;

extern "C" const float data_1017d9c4;

extern "C" const float data_1017d9c8;

extern "C" void fn_029c5f1c() {
    data_104f7f68 = 0;
    data_104f7f6c = data_1017d9c4;
    data_104f7f70 = data_1017d9c8;
    data_104f7f74 = 0x8004efu;
}
