#include "botw/safe_string.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_101beea0[];

extern "C" void* fn_02c02898(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_101beea0;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned char*)((char*)storage + 24) = 0;
    return storage;
}

namespace {
struct State {
    unsigned value;
};
struct Object {
    unsigned char padding_0[20];
    const State* state;
    unsigned char mode;
};
} // namespace

extern "C" void fn_02c02908(Object* object) {
    unsigned value = object->state->value;
    unsigned char mode = static_cast<unsigned char>(value);
    if (value >= 4u)
        mode = 0;
    object->mode = mode;
}

extern "C" void fn_030ff774(void*, void*, void*);

extern "C" unsigned char data_101bee80[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02c02a80(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101bee80;
    }
    fn_030ff774(self, (char*)self + 20, &key);
}
