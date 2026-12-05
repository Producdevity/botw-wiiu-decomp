#include "botw/safe_string.h"

extern "C" unsigned char data_1017e368[];

extern "C" unsigned char data_1017e360[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" void fn_030ff810(void*, void*, const SafeString*);

extern "C" void fn_029c91a4(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017e368;
        fn_030ff7a8(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017e360;
    }
    fn_030ff810(self, (char*)self + 24, &key);
}

extern "C" void fn_029c9218(void* p) { *((unsigned char*)p + 28) = 0; }

extern "C" void fn_029c9218(void* context);

extern "C" void fn_029c9280(void* object) { fn_029c9218(object); }

extern "C" void fn_029c9284(void* p) { *((unsigned char*)p + 28) = 1; }
