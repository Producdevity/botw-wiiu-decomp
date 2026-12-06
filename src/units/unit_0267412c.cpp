#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_026fad78(void* object, int flags);

extern "C" void fn_02672fac(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x2c0);
        fn_026fad78(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void* const data_10105fe8[];

extern "C" void* fn_02673008(void* p, int index) { return data_10105fe8[index]; }

extern "C" void fn_02674034(void* a, void* b);

extern "C" bool fn_026740e8(void* a, int* b) {
    if (*b == 3) {
        fn_02674034(a, b);
        return true;
    }
    return false;
}

extern "C" bool fn_02674354(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_026744c8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026744d4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026744e0(void* p) { return false; }

extern "C" bool fn_026744e8(void* p) { return false; }

extern "C" bool fn_026744f0(void* p) { return true; }

extern "C" bool fn_026744f8(void* p) { return false; }

extern "C" bool fn_02674500(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026747b0(const void* object) {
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

extern "C" void* fn_026747b8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026747d8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026747e0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_026747ec(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048b4a0, data_1048b4a4, data_10105fa8, Pointer,
                            data_1048b498, data_1048b49c, data_10105f98, Pointer, data_1048b490,
                            data_1048b494, data_10105f78, Token, data_10485ed8, data_10486e88,
                            data_10105f68, Token, data_10485ed0, data_10486d38, data_10105f58);

extern "C" bool fn_026747f4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" int fn_02674934(void* p) { return 12; }
