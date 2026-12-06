#include "botw/ranged_handle.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

struct Opaque_02504de4_44 {
    RangedHandle handle_0;
    unsigned char unknown_1c[8];
    unsigned char handle_24[4];

    void release() {
        fn_0378da14(handle_24);
        handle_0.release();
    }
};

struct Opaque_02504de4 {
    unsigned char unknown_0[32];
    RangedHandle handle_20;
    unsigned char unknown_3c[8];
    Opaque_02504de4_44 member_44;
};

static inline void destroy(Opaque_02504de4* self, unsigned flags) {
    if (self) {
        if (&self->member_44) {
            self->member_44.release();
        }
        self->handle_20.release();
        fn_037b7d90(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" void fn_02504de4(void* object, unsigned flags) {
    destroy(static_cast<Opaque_02504de4*>(object), flags);
}

extern "C" bool fn_02504eac(void* p) { return true; }

extern "C" bool fn_025057b4(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02505928(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02505934(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02505940(void* p) { return false; }

extern "C" bool fn_02505948(void* p) { return false; }

extern "C" bool fn_02505950(void* p) { return true; }

extern "C" bool fn_02505958(void* p) { return false; }

extern "C" bool fn_02505960(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02505ac4(const void* object) {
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

extern "C" void* fn_02505acc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02505aec(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02505af4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b530, data_1048b534, data_100d1d78, Token,
                            data_10485ed8, data_10486e88, data_100d1d68, Token, data_10485ed0,
                            data_10486d38, data_100d1d58);

extern "C" bool fn_02505b04(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
