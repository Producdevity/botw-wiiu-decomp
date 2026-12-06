#include "botw/descriptor_predicate.h"
#include "botw/ghs_intrinsics.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

typedef void (*Action)(void*);

extern "C" bool fn_027f0ce8(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    ((Action)vtable[19])(p);
    return true;
}

extern "C" unsigned char data_1057f3c4[];

namespace {
struct ContextView {
    unsigned char unknown_0[108];
    void* field0;
};
} // namespace

extern "C" void* fn_027f0e4c(void* context) {
    void* member = static_cast<ContextView*>(context)->field0;
    if (member != 0) {
        unsigned char* selected = static_cast<unsigned char*>(member);
        selected += 2116;
        return selected;
    }
    return data_1057f3c4;
}

extern "C" void* fn_027f0e4c(void* context);

extern "C" bool fn_0378da88(void* context);

extern "C" bool fn_027f109c(void* context) { return fn_0378da88(fn_027f0e4c(context)); }

extern "C" char data_101391b4[];

extern "C" char data_10263910[];

extern "C" bool fn_027f7ff0(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_101391b4;
    return fn_037b82e8(receiver, &descriptor);
}

extern "C" bool fn_027f9454(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_027f95c8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027f95d4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027f95e0(void* p) { return false; }

extern "C" bool fn_027f95e8(void* p) { return false; }

extern "C" bool fn_027f95f0(void* p) { return true; }

extern "C" bool fn_027f95f8(void* p) { return false; }

extern "C" bool fn_027f9600(void* p) { return true; }

extern "C" unsigned fn_027f9764(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_027f976c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027f978c(void* p) { return false; }

extern "C" void* fn_027f9890(void* p) { return (char*)p + 16; }

extern "C" void* fn_027f989c(void* p) { return (char*)p + 16; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b1a4, data_1048b1a8, data_10138c40, Token,
                            data_10485ed8, data_10486e88, data_10138c30, Token, data_10485ed0,
                            data_10486d38, data_10138c20);

extern "C" bool fn_027f98a4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
