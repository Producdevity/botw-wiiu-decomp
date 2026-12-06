#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_025e95cc(void* p) { return (char*)p + 16; }

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_0277e850(void* object, unsigned flags);

extern "C" void fn_025e9764(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x3c);
        fn_0277e850(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_030ea2e0(void* object);

extern "C" void fn_025ebf28(void* object) { fn_030ea2e0(object); }

extern "C" void fn_030ea2cc(void* object);

extern "C" void fn_025ebf2c(void* object) { fn_030ea2cc(object); }

extern "C" void fn_025e9c94(void*, void*);

extern "C" int fn_025ed240(void*);

extern "C" int fn_0378db34(void*);

extern "C" void fn_025ed488(void* object) {
    int handle = fn_025ed240(object);
    if (fn_0378db34((void*)handle) != 0) {
        fn_025e9c94(object, (void*)handle);
    }
}

extern "C" void fn_025ed488(void* object);

extern "C" void fn_0277f22c(void* object, int flags);

extern "C" void fn_025ed4d8(void* object, int flags) {
    fn_025ed488(object);
    fn_0277f22c(object, flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025ed74c(void* context) {
    if (!context)
        context = fn_0308e578(12);
    return context;
}

extern "C" void fn_025ed778(const float* input, float* output) {
    output[0] = input[3];
    output[1] = input[7];
    output[2] = input[11];
}

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_025ed9a4(const unsigned* value) { return *value; }

extern "C" bool fn_025edae4(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_025edc58(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025edc64(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025edc70(void* p) { return false; }

extern "C" bool fn_025edc78(void* p) { return false; }

extern "C" bool fn_025edc80(void* p) { return true; }

extern "C" bool fn_025edc88(void* p) { return false; }

extern "C" bool fn_025edc90(void* p) { return false; }

extern "C" bool fn_025edc98(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025eddfc(const void* object) {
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

extern "C" void* fn_025ede04(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025ede24(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025ede2c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_025ede38(char* self) { return *(int*)(self + 8) >= *(int*)(self + 20); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048be28, data_1048be24, data_100f1898, Pointer,
                            data_1048bc40, data_1048bc44, data_100f1878, Pointer, data_10485ed8,
                            data_10486e88, data_100f1868, Pointer, data_10485ed0, data_10486d38,
                            data_100f1858);

extern "C" bool fn_025edf44(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

namespace {
struct InferredObject {
    unsigned char unknown_0[4];
    unsigned int value;
};
} // namespace

extern "C" unsigned int fn_025ee040(const InferredObject* object) { return object->value - 160u; }

extern "C" int fn_025ee04c(int value) { return value - 160; }
