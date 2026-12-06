#include "botw/lookup_copy.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0283e7b0(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0283e924(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0283e930(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0283e93c(void* p) { return false; }

extern "C" bool fn_0283e944(void* p) { return false; }

extern "C" bool fn_0283e94c(void* p) { return true; }

extern "C" bool fn_0283e954(void* p) { return false; }

extern "C" bool fn_0283e95c(void* p) { return false; }

extern "C" bool fn_0283e964(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0283eac8(const void* object) {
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

extern "C" void* fn_0283ead0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0283eaf0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0283eaf8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_0283ec20(void* p) { return (char*)p + 16; }

extern "C" void fn_0378da14(void* handle);

struct Prefix_0283ec28 {
    unsigned char unknown_0[16];
};
struct Tail_0283ec28 {
    unsigned char unknown_00[4];
    unsigned char handle_a[12];
    unsigned char handle_b[12];
};
struct Opaque_0283ec28 : Prefix_0283ec28, Tail_0283ec28 {};
extern "C" void fn_0283ec28(Opaque_0283ec28* object, unsigned flags) {
    if (object) {
        Tail_0283ec28& tail = *object;
        if (&tail) {
            fn_0378da14(object->handle_b);
            fn_0378da14(object->handle_a);
        }
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d530, data_1048d534, data_10142fcc, Token,
                            data_10485ed8, data_10486e88, data_10142fbc, Token, data_10485ed0,
                            data_10486d38, data_10142fac);

extern "C" bool fn_0283ece0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
