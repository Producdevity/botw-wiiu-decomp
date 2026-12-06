#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_1046326c;

extern "C" unsigned char fn_0271ebdc() { return (unsigned long)data_1046326c; }

typedef signed char s8;

typedef int s32;

extern "C" void fn_02a2fcdc(void*, void*);

extern "C" void* data_104637ac;

namespace {
struct Object {
    void* owner;
    char unknown_4[0x5C];
    s8 flag_60;
    s8 flag_61;
};
} // namespace

extern "C" s32 fn_0271edc4(void* object) {
    if (data_104637ac != 0) {
        fn_02a2fcdc(data_104637ac, ((Object*)object)->owner);
    }
    ((Object*)object)->flag_60 = 0;
    ((Object*)object)->flag_61 = 0;
    return 1;
}

extern "C" bool fn_02720b7c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02720b88(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02720b94(void* p) { return false; }

extern "C" bool fn_02720b9c(void* p) { return true; }

extern "C" bool fn_02720ba4(void* p) { return false; }

extern "C" bool fn_02720bac(void* p) { return false; }

extern "C" bool fn_02720bb4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02720bc8(const void* object) {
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

extern "C" void* fn_02720bd0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02720bf0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02720bf8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c8dc, data_1048c8e0, data_1011d480, Token,
                            data_10485ed8, data_10486e88, data_1011d470, Token, data_10485ed0,
                            data_10486d38, data_1011d460);

extern "C" bool fn_02720c04(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
