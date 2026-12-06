#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0252e820(void*);

extern "C" void fn_026a528c(void*);

extern "C" void fn_0294f828(void*, void*);

extern "C" void fn_02b12dbc(void*);

namespace {
struct Object {
    void* owner_0;
    char unknown_4[0x70];
    unsigned char* flag_74;
    char unknown_78[0x10];
    char member_88[1];
    char unknown_89[0xA3];
    char member_12c[1];
};
} // namespace

extern "C" void fn_026a5294(void* object) {
    fn_0252e820(object);
    if (*static_cast<Object*>(object)->flag_74 != 0) {
        fn_02b12dbc(static_cast<Object*>(object)->member_88);
    }
    fn_026a528c(object);
    fn_0294f828(static_cast<Object*>(object)->owner_0, static_cast<Object*>(object)->member_12c);
}

extern "C" bool fn_026a57bc(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_026a5824(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026a5830(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026a583c(void* p) { return false; }

extern "C" bool fn_026a5844(void* p) { return false; }

extern "C" bool fn_026a584c(void* p) { return true; }

extern "C" bool fn_026a5854(void* p) { return false; }

extern "C" bool fn_026a585c(void* p) { return false; }

extern "C" bool fn_026a5864(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026a59c8(const void* object) {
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

extern "C" void* fn_026a59d0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026a59f0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026a59f8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_026a5a04(void* p) { return (char*)p + 68; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c470, data_1048c46c, data_1010d138, Pointer,
                            data_1048b6fc, data_1048b700, data_1010d100, Pointer, data_10485ed8,
                            data_10486e88, data_1010d0f0, Pointer, data_10485ed0, data_10486d38,
                            data_1010d0e0);

extern "C" bool fn_026a5a0c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
