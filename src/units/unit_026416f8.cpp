#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_0263e43c() { return 1; }

extern "C" void fn_0378da14(void*);

extern "C" void fn_0263e444(int value) { fn_0378da14((void*)(value + 176)); }

typedef int s32;

extern "C" void fn_0263e624(void*, void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" s32 data_100fdc00;

extern "C" void fn_0263ed00(void* object) {
    fn_0263e624(object, 0);
    fn_037b8284(object, &data_100fdc00, 0);
}

extern "C" s32 data_100fdc50;

extern "C" void fn_0263f35c(void* object) {
    fn_0263e624(object, 0);
    fn_037b8284(object, &data_100fdc50, 0);
}

extern "C" void fn_02c199ec(void*, void*);

extern "C" void fn_02c19d74(void*, void*, void*);

extern "C" void fn_0264163c(void** object, void* value) {
    fn_02c199ec(value, 0);
    fn_02c19d74(value, *object, 0);
}

extern "C" void fn_02641940(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02641ad0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02641adc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02641ae8(void* p) { return false; }

extern "C" bool fn_02641af0(void* p) { return false; }

extern "C" bool fn_02641af8(void* p) { return true; }

extern "C" bool fn_02641b00(void* p) { return false; }

extern "C" bool fn_02641b08(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02641b20(const void* object) {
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

extern "C" void* fn_02641b28(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02641b48(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02641b50(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_02641b5c(const unsigned* value) { return *value; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488fc8, data_1048c144, data_100fda98, Token,
                            data_10485ed8, data_10486e88, data_100fda88, Token, data_10485ed0,
                            data_10486d38, data_100fda78);

extern "C" bool fn_02641b64(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_02641c20(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_02641c34(void* p) { return (char*)p + 64; }
