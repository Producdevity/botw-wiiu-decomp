#include "botw/ranged_handle.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

struct Opaque_026c63dc_58 {
    RangedHandle handle_0;

    void release() { handle_0.release(); }
};

struct Opaque_026c63dc_34 {
    RangedHandle handle_0;

    void release() { handle_0.release(); }
};

struct Opaque_026c63dc {
    unsigned char unknown_0[52];
    Opaque_026c63dc_34 member_34;
    unsigned char unknown_50[8];
    Opaque_026c63dc_58 member_58;
};

extern "C" void fn_026c63dc(Opaque_026c63dc* self, unsigned flags) {
    if (self) {
        if (&self->member_58) {
            self->member_58.release();
        }
        if (&self->member_34) {
            self->member_34.release();
        }
        fn_037b7d90(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" bool fn_026c649c(void* p) { return true; }

extern "C" bool fn_026c6ca4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_026c6ce8(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_026c6e5c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026c6e68(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026c6e74(void* p) { return false; }

extern "C" bool fn_026c6e7c(void* p) { return false; }

extern "C" bool fn_026c6e84(void* p) { return true; }

extern "C" bool fn_026c6e8c(void* p) { return false; }

extern "C" bool fn_026c6e94(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026c7188(const void* object) {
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

extern "C" void* fn_026c7190(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026c71b0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026c71b8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c63c, data_1048c640, data_10111c14, Token,
                            data_10485ed8, data_10486e88, data_10111c04, Token, data_10485ed0,
                            data_10486d38, data_10111bf4);

extern "C" bool fn_026c71c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
