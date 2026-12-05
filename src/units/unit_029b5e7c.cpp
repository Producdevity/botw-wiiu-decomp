#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029b5b5c(void* p) { return false; }

extern "C" bool fn_029b5b64(void* p) { return false; }

extern "C" bool fn_029b5b70(void* p) { return true; }

extern "C" void fn_029b5c60(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029b5c74(void* p) { return true; }

extern "C" unsigned char data_1017a8fc[];

extern "C" unsigned char data_1017a8e0[];

extern "C" unsigned char data_1017a8f0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff740(void*, void*, const SafeString*);

extern "C" void fn_030ff7dc(void*, void*, void*);

extern "C" void fn_029b5de8(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1017a8e0;
            key.string = (const char*)data_1017a8fc;
            key_ref = &key;
            fn_030ff740(self, (char*)self + 20, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030ff740(self, (char*)self + 28, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017a8f0;
    }
    last_ref = key_ref;
    fn_030ff7dc(self, (char*)self + 36, last_ref);
}
