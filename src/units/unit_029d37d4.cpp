#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029d315c(void* p) { return false; }

extern "C" bool fn_029d3164(void* p) { return false; }

extern "C" bool fn_029d3170(void* p) { return true; }

extern "C" void* fn_029d317c(void* p) { return (char*)p + 32; }

extern "C" bool fn_029d32ec(void* p) { return false; }

extern "C" bool fn_029d32f4(void* p) { return false; }

extern "C" bool fn_029d3300(void* p) { return true; }

extern "C" void* fn_029d330c(void* p) { return (char*)p + 24; }

extern "C" bool fn_029d3458(void* p) { return false; }

extern "C" bool fn_029d3460(void* p) { return false; }

extern "C" bool fn_029d346c(void* p) { return true; }

extern "C" void* fn_029d3478(void* p) { return (char*)p + 24; }

extern "C" void fn_029d3528(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029d353c(void* p) { return true; }

extern "C" unsigned char data_10180554[];

extern "C" unsigned char data_10180564[];

extern "C" unsigned char data_10180540[];

extern "C" unsigned char data_10180530[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" void fn_030ff7dc(void*, void*, void*);

struct Fn029d3720Self {
    unsigned char unknown_0[20];
    void* params[4];
};

extern "C" void fn_029d3720(Fn029d3720Self* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_10180554;
    if (true) {
        fn_030ff7a8(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10180564;
    }
    if (true) {
        fn_030ff7a8(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10180540;
    }
    if (true) {
        fn_030ff7dc(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10180530;
    }
    fn_030ff7dc(self, &self->params[3], &key);
}
