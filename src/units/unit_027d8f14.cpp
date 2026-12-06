#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

typedef unsigned char u8;

namespace {
struct Node {
    unsigned char unknown_0[0x7C];
    u8* active;
};
} // namespace

extern "C" int fn_0289d8a8(void*);

extern "C" u8 fn_027d8898(void* object) {
    Node* node = (Node*)object;
    s32 result = 1;
    if (*node->active == 0 && fn_0289d8a8(object) == 0) {
        result = 0;
    }
    return result;
}

extern "C" void fn_027d92c8(void* object, unsigned flags);

extern "C" void fn_027d8960(void* object, unsigned flags) {
    teardown::destroy<fn_027d92c8, 0, 0>(object, flags);
}

extern "C" void fn_027d9da0(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10133f7c;

namespace {
struct Object {
    unsigned char unknown_0[0x3C];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_027d89c4(void* object) {
    Registration registration;

    fn_027d9da0(object);
    registration.second = &data_10263910;
    registration.first = &data_10133f7c;
    fn_030e9be0(object, ((Object*)object)->member, &registration.first);
}

extern "C" bool fn_027d9074(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027d9080(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027d908c(void* p) { return false; }

extern "C" bool fn_027d9094(void* p) { return false; }

extern "C" bool fn_027d909c(void* p) { return true; }

extern "C" bool fn_027d90a4(void* p) { return false; }

extern "C" bool fn_027d90ac(void* p) { return false; }

extern "C" bool fn_027d90b4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_027d90cc(const void* object) {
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

extern "C" void* fn_027d90d4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027d90f4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027d90fc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_027d9108(const unsigned char*) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048cf2c, data_1048cf28, data_10133f6c, Pointer,
                            data_1048cf24, data_1048cf20, data_10133f5c, Pointer, data_10485ed8,
                            data_10486e88, data_10133f4c, Pointer, data_10485ed0, data_10486d38,
                            data_10133f3c);

extern "C" bool fn_027d9110(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
