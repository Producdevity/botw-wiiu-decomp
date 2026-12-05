#include "botw/lookup_copy.h"

struct Opaque_025afff4 {
    unsigned char* flag;
    unsigned char unknown_04[596];
    unsigned char handle[36];
    unsigned char state;
};

extern "C" void fn_0378da14(void* handle);

extern "C" bool fn_025afff4(Opaque_025afff4* self, void* context) {
    self->state = 16;
    *self->flag = false;
    fn_0378da14(self->handle);
    return false;
}

extern "C" void fn_025b05e4(void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" int data_100eb714;

extern "C" void fn_025b0674(void* self) {
    char zero = 0;
    void* object = self;
    **(char**)object = zero;
    fn_025b05e4(object);
    fn_037b8284(*(void**)((char*)object + 4), &data_100eb714, 0);
}

extern "C" bool fn_025b2e44(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}
