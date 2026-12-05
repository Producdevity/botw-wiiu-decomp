#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029de154(void* p) { return false; }

extern "C" bool fn_029de15c(void* p) { return false; }

extern "C" bool fn_029de164(void* p) { return true; }

extern "C" bool fn_029de17c(void* p) { return true; }

extern "C" void fn_029de188(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_029de228(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029de23c(void* p) { return true; }

extern "C" unsigned char data_10183178[];

extern "C" unsigned char data_10183180[];

extern "C" unsigned char data_10183188[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff774(void*, void*, void*);

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" void fn_030ff810(void*, void*, const SafeString*);

extern "C" void fn_029de2c4(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_10183180;
            key.string = (const char*)data_10183178;
            key_ref = &key;
            fn_030ff774(self, (char*)self + 20, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030ff7a8(self, (char*)self + 24, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10183188;
    }
    last_ref = key_ref;
    fn_030ff810(self, (char*)self + 28, last_ref);
}

extern "C" unsigned data_104fa9dc;

extern "C" float data_104fa9e0;

extern "C" float data_104fa9e4;

extern "C" unsigned data_104fa9e8;

extern "C" const float data_10183194;

extern "C" const float data_10183198;

extern "C" void fn_029de358() {
    data_104fa9dc = 0;
    data_104fa9e0 = data_10183194;
    data_104fa9e4 = data_10183198;
    data_104fa9e8 = 0x8004efu;
}
