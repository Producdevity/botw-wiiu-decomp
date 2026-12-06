#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02a7bdc4(void* p) { return false; }

extern "C" bool fn_02a7bdcc(void* p) { return false; }

extern "C" bool fn_02a7bdd4(void* p) { return true; }

extern "C" bool fn_02a7bddc(void* p) { return true; }

extern "C" void* fn_02a7bde8(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a7bee0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char data_10196580[];

extern "C" unsigned char data_10196588[];

extern "C" unsigned char data_10196590[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0314b24c(void*, void*, void*);

extern "C" void fn_0314b1c8(void*, void*, void*);

extern "C" void fn_02a7c394(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_10196588;
            key.string = (const char*)data_10196580;
            key_ref = &key;
            fn_0314b24c(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_0314b24c(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10196590;
    }
    last_ref = key_ref;
    fn_0314b1c8(self, (char*)self + 24, last_ref);
}
