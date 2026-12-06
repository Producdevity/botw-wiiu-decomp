#include "botw/ranged_handle.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

struct Opaque_02874bc8_20 {
    RangedHandle handle_0;
    unsigned char unknown_1c[8];
    unsigned char handle_24[4];

    void release() {
        fn_0378da14(handle_24);
        handle_0.release();
    }
};

struct Opaque_02874bc8 {
    unsigned char unknown_0[32];
    Opaque_02874bc8_20 member_20;
};

extern "C" void fn_02874bc8(Opaque_02874bc8* self, unsigned flags) {
    if (self) {
        if (&self->member_20) {
            self->member_20.release();
        }
        fn_037b7d90(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" int fn_02874c60() { return 1; }

extern "C" void fn_028750e4() {}

extern "C" unsigned data_104ea9a0;

extern "C" float data_104ea9a4;

extern "C" float data_104ea9a8;

extern "C" unsigned data_104ea9ac;

extern "C" const float data_1014b1dc;

extern "C" const float data_1014b1e0;

extern "C" void fn_028751a4() {
    data_104ea9a0 = 0;
    data_104ea9a4 = data_1014b1dc;
    data_104ea9a8 = data_1014b1e0;
    data_104ea9ac = 0x8004efu;
}

extern "C" bool fn_028751e4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028751f0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028751fc(void* p) { return false; }

extern "C" bool fn_02875204(void* p) { return false; }

extern "C" bool fn_0287520c(void* p) { return true; }

extern "C" bool fn_02875214(void* p) { return false; }

extern "C" bool fn_0287521c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02875234(const void* object) {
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

extern "C" void* fn_0287523c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0287525c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02875264(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c278, data_1048c27c, data_1014b154, Token,
                            data_10485ed8, data_10486e88, data_1014b144, Token, data_10485ed0,
                            data_10486d38, data_1014b134);

extern "C" bool fn_02875274(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
