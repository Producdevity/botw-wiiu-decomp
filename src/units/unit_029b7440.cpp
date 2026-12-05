#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029b7100(void* p) { return false; }

extern "C" bool fn_029b7108(void* p) { return false; }

extern "C" bool fn_029b7114(void* p) { return true; }

extern "C" void fn_029b7270(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029b7284(void* p) { return true; }

extern "C" void fn_030ff740(void*, void*, const SafeString*);

extern "C" unsigned char data_1017b1ac[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029b7400(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017b1ac;
    }
    fn_030ff740(self, (char*)self + 20, &key);
}
