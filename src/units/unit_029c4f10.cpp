#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029c4a48(void* p) { return false; }

extern "C" bool fn_029c4a50(void* p) { return false; }

extern "C" bool fn_029c4a5c(void* p) { return true; }

extern "C" void fn_029c4b38(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_029c4b4c(void* context);

extern "C" int fn_029c4ba4(void* context) {
    fn_029c4b4c(context);
    return true;
}

extern "C" unsigned char data_1017d6a0[];

extern "C" unsigned char data_1017d6b8[];

extern "C" unsigned char data_1017d6ac[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" void fn_030ff740(void*, void*, const SafeString*);

extern "C" void fn_029c4e7c(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1017d6b8;
            key.string = (const char*)data_1017d6a0;
            key_ref = &key;
            fn_030ff7a8(self, (char*)self + 20, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030ff7a8(self, (char*)self + 24, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017d6ac;
    }
    last_ref = key_ref;
    fn_030ff740(self, (char*)self + 28, last_ref);
}
