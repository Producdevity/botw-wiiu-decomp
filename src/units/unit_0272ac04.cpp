#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02729a94(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" int fn_02729ae8() { return 1; }

extern "C" void fn_0272a4f4(void* object) {
    char* value = *(char**)((char*)object + 48);
    float second = *(float*)(value);
    *(float*)((char*)object + 64) = second;
    *(float*)((char*)object + 68) = second;
}

extern "C" bool fn_0272ac68(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0272acac(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_0272adfc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0272ae08(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0272ae14(void* p) { return false; }

extern "C" bool fn_0272ae1c(void* p) { return false; }

extern "C" bool fn_0272ae24(void* p) { return true; }

extern "C" bool fn_0272ae2c(void* p) { return false; }

extern "C" bool fn_0272ae34(void* p) { return false; }

extern "C" bool fn_0272ae3c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0272b174(const void* object) {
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

extern "C" void* fn_0272b17c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0272b19c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0272b1a4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c928, data_1048c92c, data_1011e8fc, Token,
                            data_10485ed8, data_10486e88, data_1011e8ec, Token, data_10485ed0,
                            data_10486d38, data_1011e8dc);

extern "C" bool fn_0272b1b0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
