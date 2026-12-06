#include "botw/ranged_handle.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

struct Opaque_02600a98_6c {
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

struct Opaque_02600a98 {
    unsigned char unknown_0[108];
    Opaque_02600a98_6c member_6c;
};

static inline void destroy(Opaque_02600a98* self, unsigned flags) {
    if (self) {
        if (&self->member_6c) {
            self->member_6c.release();
        }
        fn_037b7d90(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" void fn_02600a98(void* object, unsigned flags) {
    destroy(static_cast<Opaque_02600a98*>(object), flags);
}

extern "C" bool fn_02600b38(void* p) { return true; }

extern "C" bool fn_02b33a1c(void*);

extern "C" bool fn_0378dacc(void*, void*);

struct Opaque_fn_0260252c {
    unsigned char unknown_0[76];
    void* key;
    unsigned char unknown_50[28];
    unsigned char member_6c[36];
    unsigned char member_90[28];
    int state;
    unsigned char unknown_b0[28];
    bool ready;
};

extern "C" bool fn_0260252c(Opaque_fn_0260252c* object) {
    if (fn_02b33a1c(object->member_6c) && fn_0378dacc(object->member_90, object->key) &&
        object->state == 2) {
        object->ready = true;
        return true;
    }
    return false;
}

extern "C" bool fn_02602920(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02602964(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_026029a8(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02602b1c(void* p) { return false; }

extern "C" bool fn_02602b24(void* p) { return false; }

extern "C" bool fn_02602b2c(void* p) { return true; }

extern "C" bool fn_02602b34(void* p) { return false; }

extern "C" bool fn_02602b3c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02602fc0(const void* object) {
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

extern "C" void* fn_02602fc8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02602fe8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02602ff0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bec4, data_1048bec8, data_100f46a0, Token,
                            data_10485ed8, data_10486e88, data_100f4690, Token, data_10485ed0,
                            data_10486d38, data_100f4680);

extern "C" bool fn_02603078(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
