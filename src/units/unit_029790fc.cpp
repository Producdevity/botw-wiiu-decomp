#include "botw/ranged_handle.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

struct Opaque_02977154_40 {
    RangedHandle handle_0;
    unsigned char unknown_1c[8];
    unsigned char handle_24[4];
    unsigned char unknown_28[8];
    unsigned char handle_30[4];

    void release() {
        fn_0378da14(handle_30);
        fn_0378da14(handle_24);
        handle_0.release();
    }
};

struct Opaque_02977154 {
    unsigned char unknown_0[64];
    Opaque_02977154_40 member_40;
};

extern "C" void fn_02977154(Opaque_02977154* self, unsigned flags) {
    if (self) {
        if (&self->member_40) {
            self->member_40.release();
        }
        fn_037b7d90(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" bool fn_029771f4(void* p) { return true; }

extern "C" unsigned data_104f42a8;

extern "C" float data_104f42ac;

extern "C" float data_104f42b0;

extern "C" unsigned data_104f42b4;

extern "C" const float data_101729c8;

extern "C" const float data_101729cc;

extern "C" void fn_029790fc() {
    data_104f42a8 = 0;
    data_104f42ac = data_101729c8;
    data_104f42b0 = data_101729cc;
    data_104f42b4 = 0x8004efu;
}

extern "C" bool fn_0297913c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02979180(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_029791c4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_02979208(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0297937c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02979388(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02979394(void* p) { return false; }

extern "C" bool fn_0297939c(void* p) { return false; }

extern "C" bool fn_029793a4(void* p) { return true; }

extern "C" bool fn_029793ac(void* p) { return false; }

extern "C" bool fn_029793b4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_029799c8(const void* object) {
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

extern "C" void* fn_029799d0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_029799f0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029799f8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e2b8, data_1048e2b4, data_101727a0, Token,
                            data_10485ed8, data_10486e88, data_10172790, Token, data_10485ed0,
                            data_10486d38, data_10172780);

extern "C" bool fn_02979a08(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
