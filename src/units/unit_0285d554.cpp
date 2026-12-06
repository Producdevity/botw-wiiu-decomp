#include "botw/lookup_copy.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0285cb1c(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x40);
        fn_037b7d90(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_0285cb78(void* p) { return true; }

namespace {
struct Inner {
    unsigned char unknown_0[0x10];
    unsigned int flags;
};

struct Outer {
    unsigned char unknown_0[0x3B0];
    Inner* inner;
};
} // namespace

extern "C" void fn_0285d4d0(void** object) {
    Inner* inner = static_cast<Outer*>(*object)->inner;
    inner->flags &= ~0x40u;
}

extern "C" bool fn_0285d5a8(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0285d71c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0285d728(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0285d734(void* p) { return false; }

extern "C" bool fn_0285d73c(void* p) { return false; }

extern "C" bool fn_0285d744(void* p) { return true; }

extern "C" bool fn_0285d74c(void* p) { return false; }

extern "C" bool fn_0285d754(void* p) { return true; }

extern "C" unsigned fn_0285d8ac(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_0285d8b4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0285d8d4(void* p) { return false; }

extern "C" void* fn_0285d8e8(void* p) { return (char*)p + 16; }

extern "C" void fn_0308e6d0(void*);

namespace {
inline void destroy(void* object, int flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378da14((char*)object + 0x10);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_0285d8f0(void* object, unsigned flags) { destroy(object, flags); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d738, data_1048d73c, data_10148050, Token,
                            data_10485ed8, data_10486e88, data_10148040, Token, data_10485ed0,
                            data_10486d38, data_10148030);

extern "C" bool fn_0285d940(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
