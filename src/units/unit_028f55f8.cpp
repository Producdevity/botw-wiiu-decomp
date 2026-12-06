#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/lookup_copy.h"
#include "botw/lookup_scalar.h"
#include "botw/runtime_type_chain.h"

namespace {
struct Object {
    void* owner;
};
} // namespace

extern "C" void* fn_02b5bee0(void* context);

extern "C" bool fn_0378da88(void* context);

extern "C" unsigned char fn_028f1b94(void* context) {
    const Object* object = static_cast<const Object*>(context);
    return static_cast<unsigned char>(fn_0378da88(fn_02b5bee0(object->owner)) ^ 1u);
}

extern "C" void fn_028f5840(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" const unsigned char data_10263910;

namespace {
struct Context {
    void* payload;
    const void* dispatch;
};
} // namespace

extern "C" void* fn_028f5854(void* memory, void* payload) {
    __schedule_barrier();
    if (!memory) {
        memory = fn_0308e578(sizeof(Context));
        if (!memory)
            return memory;
    }
    Context* context = static_cast<Context*>(memory);
    context->payload = payload;
    context->dispatch = &data_10263910;
    return memory;
}

extern "C" bool fn_028f58a4(void* p, unsigned i) {
    unsigned short bit = 1u << i;
    unsigned short v = *(unsigned short*)p;
    return (v & bit) != 0;
}

// Observed behavior: write one float to two adjacent elements. Original type and symbol names are
// unknown.
extern "C" void fn_028f5a94(float* values, float value) {
    values[0] = value;
    values[1] = value;
}

extern "C" void fn_028f5aa0(float* values, float value) { values[2] = value; }

extern "C" bool fn_028f5aa8(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_028f5b10(void* owner, const unsigned char* input, const void* key) {
    return lookup_copy::store_scalar<4>(owner, input, key);
}

extern "C" bool fn_028f5ce0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028f5cec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028f5cf8(void* p) { return false; }

extern "C" bool fn_028f5d00(void* p) { return false; }

extern "C" bool fn_028f5d08(void* p) { return true; }

extern "C" bool fn_028f5d10(void* p) { return false; }

extern "C" bool fn_028f5d18(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028f5fc8(const void* object) {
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

extern "C" void* fn_028f5fd0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028f5ff0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028f5ff8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_028f6004(void* p) { return (char*)p + 16; }

extern "C" void* fn_028f6010(void* p) { return (char*)p + 16; }

extern "C" bool fn_028f6048(void* p, unsigned i) {
    unsigned char bit = 1u << i;
    unsigned char v = *(unsigned char*)p;
    return (v & bit) != 0;
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dc38, data_1048dc3c, data_1015d5b4, Token,
                            data_10485ed8, data_10486e88, data_1015d5a4, Token, data_10485ed0,
                            data_10486d38, data_1015d594);

extern "C" bool fn_028f6068(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void* fn_028f6124(void* p) { return (char*)p + 4; }
