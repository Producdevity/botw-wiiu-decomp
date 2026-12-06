#include "botw/descriptor_predicate.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02660274(void* object, int value, int index, int count, int extra) {
    *(int*)((char*)object + 12) = count;
    *(int*)((char*)object + 8) = index;
    *(int*)((char*)object + 16) = extra;
    *(int*)object = value;
}

namespace {
struct Object {
    void* owner;
};
} // namespace

extern "C" void* fn_037966a8(void* context);

extern "C" void fn_0344ba94(void* context, const unsigned* mode);

extern "C" void fn_02661104(void* context) {
    void* state = fn_037966a8(static_cast<Object*>(context)->owner);
    if (state) {
        unsigned mode = 2;
        fn_0344ba94(state, &mode);
    }
}

extern "C" bool fn_02661d14(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02661d20(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02661d2c(void* p) { return false; }

extern "C" bool fn_02661d34(void* p) { return false; }

extern "C" bool fn_02661d3c(void* p) { return true; }

extern "C" bool fn_02661d44(void* p) { return false; }

extern "C" bool fn_02661d4c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02661d64(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

namespace {
struct PointerArray {
    unsigned int count;
    void* const* entries;
    bool contains(unsigned int index) const {
        return static_cast<unsigned int>(index) < static_cast<unsigned int>(count);
    }
};

struct ObjectFields {
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_02661d6c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02661d8c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02661d94(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" char data_101033ac[];

extern "C" char data_10263910[];

extern "C" bool fn_02661da0(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_101033ac;
    return fn_037b82e8(receiver, &descriptor);
}

extern "C" char data_10103288[];

extern "C" bool fn_02661ddc(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_10103288;
    return fn_037b82e8(receiver, &descriptor);
}

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048c2a8, data_1048c2ac, data_10103328, Pointer,
                            data_1048c298, data_1048c29c, data_101032f0, Pointer, data_104892c8,
                            data_1048b1fc, data_101032b8, Token, data_10485ed8, data_10486e88,
                            data_101032a8, Token, data_10485ed0, data_10486d38, data_10103298);

extern "C" bool fn_02661e98(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
