#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_02a4b824(void* p) { return false; }

extern "C" bool fn_02a4b82c(void* p) { return false; }

extern "C" bool fn_02a4b834(void* p) { return true; }

extern "C" bool fn_02a4b844(void* p) { return true; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a4b8dc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" unsigned char data_1018b544[];

extern "C" unsigned char data_1018b534[];

extern "C" unsigned char data_1018b554[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0314b194(void*, void*, void*);

extern "C" void fn_0314b24c(void*, void*, void*);

extern "C" void fn_02a4be6c(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1018b534;
            key.string = (const char*)data_1018b544;
            key_ref = &key;
            fn_0314b194(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_0314b24c(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1018b554;
    }
    last_ref = key_ref;
    fn_0314b24c(self, (char*)self + 24, last_ref);
}
