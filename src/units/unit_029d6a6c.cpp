#include "botw/safe_string.h"

extern "C" bool fn_029d6740(void* p) { return false; }

extern "C" bool fn_029d6748(void* p) { return false; }

extern "C" bool fn_029d6754(void* p) { return true; }

extern "C" void* fn_029d6760(void* p) { return (char*)p + 24; }

extern "C" bool fn_029d68ec(void* p) { return true; }

extern "C" unsigned char data_1018140c[];

extern "C" unsigned char data_101813f8[];

extern "C" unsigned char data_1018141c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff810(void*, void*, const SafeString*);

extern "C" void fn_029d69d8(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_101813f8;
            key.string = (const char*)data_1018140c;
            key_ref = &key;
            fn_030ff810(self, (char*)self + 20, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030ff810(self, (char*)self + 24, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1018141c;
    }
    last_ref = key_ref;
    fn_030ff810(self, (char*)self + 28, last_ref);
}
