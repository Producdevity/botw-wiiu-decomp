#include "botw/ranged_handle.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

struct Opaque_02857880 {
    unsigned char unknown_0[68];
    RangedHandle handle_44;
};

static inline void destroy(Opaque_02857880* self, unsigned flags) {
    if (self) {
        self->handle_44.release();
        fn_037b7d90(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" void fn_02857880(void* object, unsigned flags) {
    destroy(static_cast<Opaque_02857880*>(object), flags);
}

extern "C" bool fn_02857900(void* p) { return true; }

extern "C" bool fn_0285817c(void* p) { return false; }

extern "C" bool fn_02858184(void* p) { return false; }

extern "C" bool fn_0285818c(void* p) { return true; }

extern "C" bool fn_02858194(void* p) { return false; }

extern "C" bool fn_0285819c(void* p) { return false; }

extern "C" bool fn_028581a4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028581bc(const void* object) {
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

extern "C" void* fn_028581c4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028581e4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028581ec(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d6d0, data_1048d6d4, data_101471f8, Token,
                            data_10485ed8, data_10486e88, data_101471e8, Token, data_10485ed0,
                            data_10486d38, data_101471d8);

extern "C" bool fn_028581fc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
