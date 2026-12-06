#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02b27110(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02b27110((char*)object + 0x3C, 2U);
        fn_037b7d90(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_0272c5b8(void* object, unsigned flags) { destroy(object, flags); }

namespace {
struct ClassInfo {
    char unknown_0[0x2BC];
    int* (*get_value)(void*);
};
struct Owner {
    char unknown_0[0xE8];
    ClassInfo* info;
};
struct Object {
    Owner* owner;
    char unknown_4[0x38];
    char member[0x174];
    int value;
    unsigned char skip_init;
};
} // namespace

extern "C" void fn_02b27414(void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" int data_1011f0d0;

extern "C" void fn_0272c6c0(void* object, void* context) {
    int* source;
    int value;
    Owner* owner;
    if (((Object*)object)->skip_init == 0) {
        fn_02b27414(((Object*)object)->member);
    }
    owner = ((Object*)object)->owner;
    source = owner->info->get_value(owner);
    value = 1;
    if (source != 0) {
        value = *source;
    }
    ((Object*)object)->value = value;
    fn_037b8284(object, &data_1011f0d0, context);
}

extern "C" bool fn_0272d0c8(void* p) { return false; }

extern "C" bool fn_0272d0d0(void* p) { return false; }

extern "C" bool fn_0272d0d8(void* p) { return true; }

extern "C" bool fn_0272d0e0(void* p) { return false; }

extern "C" bool fn_0272d0e8(void* p) { return false; }

extern "C" bool fn_0272d0f0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0272d108(const void* object) {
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
    unsigned char storage[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_0272d110(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0272d130(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0272d138(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0272d144(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c99c, data_1048c9a0, data_1011eed0, Token,
                            data_10485ed8, data_10486e88, data_1011eec0, Token, data_10485ed0,
                            data_10486d38, data_1011eeb0);

extern "C" bool fn_0272d184(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
