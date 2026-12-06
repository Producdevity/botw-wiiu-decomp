#include "botw/ranged_handle.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

struct Opaque_028a6284_44 {
    RangedHandle handle_0;

    void release() { handle_0.release(); }
};

struct Opaque_028a6284_20 {
    RangedHandle handle_0;

    void release() { handle_0.release(); }
};

struct Opaque_028a6284 {
    unsigned char unknown_0[32];
    Opaque_028a6284_20 member_20;
    unsigned char unknown_3c[8];
    Opaque_028a6284_44 member_44;
};

extern "C" void fn_028a6284(Opaque_028a6284* self, unsigned flags) {
    if (self) {
        if (&self->member_44) {
            self->member_44.release();
        }
        if (&self->member_20) {
            self->member_20.release();
        }
        fn_037b7d90(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" bool fn_028a6344(void* p) { return true; }

extern "C" unsigned data_104eca8c;

extern "C" float data_104eca90;

extern "C" float data_104eca94;

extern "C" unsigned data_104eca98;

extern "C" const float data_10153fbc;

extern "C" const float data_10153fc0;

extern "C" void fn_028a660c() {
    data_104eca8c = 0;
    data_104eca90 = data_10153fbc;
    data_104eca94 = data_10153fc0;
    data_104eca98 = 0x8004efu;
}

extern "C" bool fn_028a664c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028a6658(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028a6664(void* p) { return false; }

extern "C" bool fn_028a666c(void* p) { return false; }

extern "C" bool fn_028a6674(void* p) { return true; }

extern "C" bool fn_028a667c(void* p) { return false; }

extern "C" bool fn_028a6684(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028a669c(const void* object) {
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

extern "C" void* fn_028a66a4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028a66c4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028a66cc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048da88, data_1048da8c, data_10153f34, Token,
                            data_10485ed8, data_10486e88, data_10153f24, Token, data_10485ed0,
                            data_10486d38, data_10153f14);

extern "C" bool fn_028a66dc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
