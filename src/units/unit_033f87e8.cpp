#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"

extern "C" unsigned char data_102bfb20[];

extern "C" unsigned char data_102bfb30[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_033f26f0(void*);

extern "C" void fn_033f2848(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        {
            const void* const table = data_102bfb30;
            (*(const void**)((char*)object + 32)) = table;
        }
        {
            const void* const table2 = data_102bfb20;
            (*(const void**)((char*)object + 396)) = table2;
        }
        fn_033f26f0(object);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" int fn_033f8724(void* object) {
    *(int*)((char*)object + 1708) = -1;
    return 1;
}

extern "C" void fn_033f8824(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" const unsigned char data_10263910;

namespace {
struct Context {
    void* payload;
    const void* dispatch;
};
} // namespace

extern "C" void* fn_033f8c14(void* memory, void* payload) {
    __schedule_barrier();
    if (!memory) {
        memory = fn_0308e578(sizeof(Context));
        if (!memory)
            return memory;
    }
    Context* context = static_cast<Context*>(memory);
    context->payload = payload;
    context->dispatch = &data_10263910;
    return memory;
}

namespace {
struct InferredObject {
    unsigned int value;
};
} // namespace

extern "C" void fn_033f8c64(InferredObject* object, unsigned int bits) {
    object->value = static_cast<unsigned int>(object->value | bits);
}

extern "C" unsigned int fn_033f8c9c(const InferredObject* object) { return object->value + 8u; }

extern "C" void* fn_033f8ca8(void* p, unsigned i) {
    char* base = *(char**)((char*)p + 4);
    if (i < *(unsigned*)((char*)p + 0))
        base += i * 12;
    return base;
}

extern "C" void fn_033f8d04(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_033f8d48(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_033f8ee8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_033f8fa8(void* p) { return true; }

extern "C" bool fn_033f8fb4(void* p) { return true; }

extern "C" void fn_033f8fdc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_033f9598(void* p, unsigned i) {
    char* base = *(char**)((char*)p + 4);
    if (i < *(unsigned*)((char*)p + 0))
        base += i * 4;
    return base;
}

extern "C" int fn_033f95b4(unsigned value, int index, int count, int extra) {
    return (value & ~count) | ((extra << index) & count);
}
