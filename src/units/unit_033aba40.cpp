#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"

extern "C" void fn_033a5600(void* context);

extern "C" void fn_033a5688(void* context);

extern "C" void fn_033a57e4(void* context) {
    __schedule_barrier();
    fn_033a5600(context);
    fn_033a5688(context);
}

struct Opaque_033a5e98 {
    unsigned char unknown_0[60];
    unsigned int value;
};

extern "C" bool fn_033a5e98(const Opaque_033a5e98* object) { return object->value != 0; }

extern "C" void fn_0314dd84(void*, void*, void*, float);

extern "C" void fn_033a5f20(void*);

namespace {
struct TransformValueTarget {
    char unknown_0[0xC];
    char transform[0xC];
    float value;
    void* target;
};
} // namespace

extern "C" void fn_033a609c(void* object, float value) {
    TransformValueTarget* self = static_cast<TransformValueTarget*>(object);
    if (self->target != 0) {
        self->value = value;
        fn_033a5f20(self);
        fn_0314dd84(self->target, self, self->transform, self->value);
    }
}

extern "C" void fn_033a609c(void*, float);

extern "C" void fn_033a60f0(void* object, int value, float scale) {
    *(int*)((char*)object + 28) = value;
    fn_033a609c(object, scale);
}

namespace {
struct Block {
    float v0;
    float v1;
    float v2;
    float v3;
    float v4;
    float v5;
    float v6;
    int tail;
};
} // namespace

extern "C" void fn_033a60f8(void* destination, void* source) {
    Block* dst = (Block*)destination;
    Block* src = (Block*)source;
    dst->v6 = src->v6;
    dst->tail = src->tail;
    dst->v0 = src->v0;
    dst->v1 = src->v1;
    dst->v2 = src->v2;
    dst->v3 = src->v3;
    dst->v4 = src->v4;
    dst->v5 = src->v5;
}

extern "C" unsigned char* fn_033a6190(unsigned char* object) { return object + 12; }

extern "C" void* fn_033a6198(void* object) { return object; }

struct Opaque_0314dbe4;

extern "C" unsigned int fn_0314dbe4(const Opaque_0314dbe4* object);

extern "C" unsigned int fn_033a63d0(void* object) {
    return fn_0314dbe4(*(const Opaque_0314dbe4**)((char*)object + 28));
}

extern "C" void fn_033a6960() {}

struct Opaque_029505d0;

extern "C" void* fn_033a6bcc(const Opaque_029505d0* object);

extern "C" unsigned fn_0314eeb8(void* p);

extern "C" void fn_033a6f6c(int handle) {
    void* object = fn_033a6bcc((const Opaque_029505d0*)handle);
    if (object != 0) {
        fn_0314eeb8(object);
    }
}

extern "C" void fn_031362c8(int, int);

extern "C" void fn_033a7b88(int value, int index) { fn_031362c8(index, value + 72); }

extern "C" void fn_033a7118(void* context);

extern "C" void fn_033a8c6c(void* context);

extern "C" void fn_033a8c88(void* context) {
    __schedule_barrier();
    fn_033a7118(context);
    fn_033a8c6c(context);
}

extern "C" void fn_033abf98(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" const float data_102b9eb0;

extern "C" float fn_033abfac(void* p) { return data_102b9eb0; }

extern "C" void fn_033abfb8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_033abfcc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
