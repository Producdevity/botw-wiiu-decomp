#include "botw/ranged_handle.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

struct Opaque_02844aac_48 {
    RangedHandle handle_0;

    void release() { handle_0.release(); }
};

struct Opaque_02844aac {
    unsigned char unknown_0[56];
    unsigned char handle_38[4];
    unsigned char unknown_3c[12];
    Opaque_02844aac_48 member_48;
};

extern "C" void fn_02844aac(Opaque_02844aac* self, unsigned flags) {
    if (self) {
        if (&self->member_48) {
            self->member_48.release();
        }
        fn_0378da14(self->handle_38);
        fn_037b7d90(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" bool fn_02844b3c(void* p) { return true; }

extern "C" bool fn_02845980(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_02845ad0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02845adc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02845ae8(void* p) { return false; }

extern "C" bool fn_02845af0(void* p) { return false; }

extern "C" bool fn_02845af8(void* p) { return true; }

extern "C" bool fn_02845b00(void* p) { return false; }

extern "C" bool fn_02845b08(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02845cb0(const void* object) {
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

extern "C" void* fn_02845cb8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02845cd8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02845ce0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d5e0, data_1048d5e4, data_10143f60, Token,
                            data_10485ed8, data_10486e88, data_10143f50, Token, data_10485ed0,
                            data_10486d38, data_10143f40);

extern "C" bool fn_02845cf0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
