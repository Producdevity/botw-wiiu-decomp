#include "botw/ranged_handle.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

struct Opaque_026c8e3c_4c {
    RangedHandle handle_0;

    void release() { handle_0.release(); }
};

struct Opaque_026c8e3c_28 {
    RangedHandle handle_0;

    void release() { handle_0.release(); }
};

struct Opaque_026c8e3c {
    unsigned char unknown_0[40];
    Opaque_026c8e3c_28 member_28;
    unsigned char unknown_44[8];
    Opaque_026c8e3c_4c member_4c;
};

extern "C" void fn_026c8e3c(Opaque_026c8e3c* self, unsigned flags) {
    if (self) {
        if (&self->member_4c) {
            self->member_4c.release();
        }
        if (&self->member_28) {
            self->member_28.release();
        }
        fn_037b7d90(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" bool fn_026c8efc(void* p) { return true; }

extern "C" bool fn_026c9790(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_026c97d4(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_026c9948(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026c9954(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026c9960(void* p) { return false; }

extern "C" bool fn_026c9968(void* p) { return false; }

extern "C" bool fn_026c9970(void* p) { return true; }

extern "C" bool fn_026c9978(void* p) { return false; }

extern "C" bool fn_026c9980(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026c9c74(const void* object) {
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

extern "C" void* fn_026c9c7c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026c9c9c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026c9ca4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c670, data_1048c66c, data_10112460, Token,
                            data_10485ed8, data_10486e88, data_10112450, Token, data_10485ed0,
                            data_10486d38, data_10112440);

extern "C" bool fn_026c9cb4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
