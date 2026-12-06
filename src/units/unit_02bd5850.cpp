#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

typedef float f32;

extern "C" void* fn_02c0378c(void* holder);

namespace {
struct Source {
    unsigned char unknown_0[0x798];
    f32 x;
    unsigned char unknown_79c[0xC];
    f32 y;
    unsigned char unknown_7ac[0xC];
    f32 z;
};

struct PositionCopyTarget {
    unsigned char unknown_0[0x10];
    unsigned char holder[0x18];
    f32 x;
    f32 y;
    f32 z;
};
} // namespace

extern "C" void fn_02bd55c8(void* object_ptr, void* unused) {
    PositionCopyTarget* object = static_cast<PositionCopyTarget*>(object_ptr);
    Source* source = (Source*)fn_02c0378c(object->holder);
    if (source != 0) {
        object->x = source->x;
        object->y = source->y;
        object->z = source->z;
    }
}

namespace {
struct Node {
    unsigned char unknown_0[0xB];
    unsigned char flags;
};
} // namespace

extern "C" int fn_02bd5618(void*);

extern "C" int fn_02bd5804(void* object) {
    int result = 1;
    if (fn_02bd5618(object) == 0) {
        result = ((Node*)object)->flags & 1;
    }
    return result;
}

extern "C" bool fn_02bd5910(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bd591c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bd5928(void* p) { return false; }

extern "C" bool fn_02bd5930(void* p) { return false; }

extern "C" bool fn_02bd5938(void* p) { return true; }

extern "C" bool fn_02bd5940(void* p) { return false; }

extern "C" bool fn_02bd5948(void* p) { return false; }

extern "C" bool fn_02bd5950(void* p) { return true; }

extern "C" void* fn_02bd595c(void*, void*) { return 0; }

extern "C" int fn_02bd5964(const void*) { return 0; }

extern "C" bool fn_02bd596c(void* p) { return true; }

extern "C" void* fn_02bd5974(const void*) { return 0; }

extern "C" bool fn_02bd597c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bd5990(void*) {}

extern "C" void* fn_02bd5994(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bd599c(void*, const void*) { return true; }

extern "C" bool fn_02bd59a4(void* p) { return true; }

extern "C" bool fn_02bd59b4(void* p) { return false; }

extern "C" bool fn_02bd59bc(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fc8c, data_104905f0, data_101ba410, Pointer,
                            data_1048fbdc, data_10490534, data_101ba400, Pointer, data_10485ed4,
                            data_10486d3c, data_101ba3f0, Pointer, data_10485ed0, data_10486d38,
                            data_101ba3e0);

extern "C" bool fn_02bd59c4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
