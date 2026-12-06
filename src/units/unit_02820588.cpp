#include "botw/descriptor_predicate.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0281e794(void* p) { *(int*)((char*)p + 24) = 0; }

typedef int s32;

extern "C" int fn_0280034c(void*);

namespace {
struct Object {
    s32 base;
    char unknown_4[0x184];
    s32 value_188;
};
} // namespace

extern "C" s32 fn_0281ed24(void* object) {
    if (fn_0280034c(object) == 0) {
        return 0;
    }
    ((Object*)object)->value_188 = ((Object*)object)->base + 0x3D4;
    return 1;
}

extern "C" void fn_0281ed80(void* p, unsigned v) { *(unsigned*)((char*)p + 28) = v; }

extern "C" bool fn_0282084c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02820858(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02820864(void* p) { return false; }

extern "C" bool fn_0282086c(void* p) { return false; }

extern "C" bool fn_02820874(void* p) { return true; }

extern "C" bool fn_0282087c(void* p) { return false; }

extern "C" bool fn_02820884(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0282089c(const void* object) {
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

extern "C" void* fn_028208a4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028208c4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028208cc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_028208dc(void* p) { return (char*)p + 16; }

extern "C" char data_1013e8fc[];

extern "C" char data_10263910[];

extern "C" bool fn_028208e4(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_1013e8fc;
    return fn_037b82e8(receiver, &descriptor);
}

extern "C" char data_1013e73c[];

extern "C" bool fn_02820990(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_1013e73c;
    return fn_037b82e8(receiver, &descriptor);
}

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048d370, data_1048d374, data_1013e814, Pointer,
                            data_1048d0f8, data_1048d0fc, data_1013e7c4, Pointer, data_104892c8,
                            data_1048b1fc, data_1013e76c, Token, data_10485ed8, data_10486e88,
                            data_1013e75c, Token, data_10485ed0, data_10486d38, data_1013e74c);

extern "C" bool fn_02820a4c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
