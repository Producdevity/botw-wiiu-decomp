#include "botw/safe_string.h"

extern "C" bool fn_029d7764(void* p) { return false; }

extern "C" bool fn_029d776c(void* p) { return false; }

extern "C" bool fn_029d7778(void* p) { return true; }

extern "C" void* fn_029d7784(void* p) { return (char*)p + 24; }

extern "C" unsigned char data_10181898[];

extern "C" unsigned char data_10181880[];

extern "C" unsigned char data_1018188c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff740(void*, void*, const SafeString*);

extern "C" void fn_030ff7dc(void*, void*, void*);

extern "C" void fn_029d7930(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_10181880;
            key.string = (const char*)data_10181898;
            key_ref = &key;
            fn_030ff740(self, (char*)self + 20, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030ff7dc(self, (char*)self + 28, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1018188c;
    }
    last_ref = key_ref;
    fn_030ff7dc(self, (char*)self + 32, last_ref);
}

extern "C" unsigned data_104f9ff4;

extern "C" float data_104f9ff8;

extern "C" float data_104f9ffc;

extern "C" unsigned data_104fa000;

extern "C" const float data_101818a4;

extern "C" const float data_101818a8;

extern "C" void fn_029d79c4() {
    data_104f9ff4 = 0;
    data_104f9ff8 = data_101818a4;
    data_104f9ffc = data_101818a8;
    data_104fa000 = 0x8004efu;
}
