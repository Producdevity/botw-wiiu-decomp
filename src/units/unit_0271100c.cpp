#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_027092dc(const unsigned char*) { return false; }

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_0277e850(void* object, unsigned flags);

extern "C" void fn_02709550(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0xb0);
        fn_0378da14(static_cast<unsigned char*>(object) + 0xa4);
        fn_0378da14(static_cast<unsigned char*>(object) + 0x98);
        fn_0378da14(static_cast<unsigned char*>(object) + 0x8c);
        fn_0277e850(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_02710c2c(void* object);

extern "C" void fn_0277f22c(void* object, int flags);

extern "C" void fn_02710fc8(void* object, int flags) {
    fn_02710c2c(object);
    fn_0277f22c(object, flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0271123c(void* context) {
    if (!context)
        context = fn_0308e578(12);
    return context;
}

extern "C" void fn_02711268(const float* input, float* output) {
    output[0] = input[3];
    output[1] = input[7];
    output[2] = input[11];
}

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_02711494(const unsigned* value) { return *value; }

extern "C" bool fn_027115d4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02711618(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0271178c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02711798(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027117a4(void* p) { return false; }

extern "C" bool fn_027117ac(void* p) { return false; }

extern "C" bool fn_027117b4(void* p) { return true; }

extern "C" bool fn_027117bc(void* p) { return false; }

extern "C" bool fn_027117c4(void* p) { return false; }

extern "C" bool fn_027117cc(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02711ac0(const void* object) {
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

extern "C" void* fn_02711ac8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02711ae8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02711af0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02711afc(char* self) { return *(int*)(self + 8) >= *(int*)(self + 20); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c868, data_1048c864, data_1011adc8, Pointer,
                            data_1048bc40, data_1048bc44, data_1011ada8, Pointer, data_10485ed8,
                            data_10486e88, data_1011ad98, Pointer, data_10485ed0, data_10486d38,
                            data_1011ad88);

extern "C" bool fn_02711c08(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

namespace {
struct InferredObject {
    unsigned char unknown_0[4];
    unsigned int value;
};
} // namespace

extern "C" unsigned int fn_02711d04(const InferredObject* object) { return object->value - 160u; }

extern "C" int fn_02711d10(int value) { return value - 160; }
