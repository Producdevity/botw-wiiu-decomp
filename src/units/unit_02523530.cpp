#include "botw/runtime_type_chain.h"

extern "C" unsigned int fn_0348609c(int);

extern "C" void fn_03489294(void*, int);

namespace {
struct Object {
    char unknown_0[0x17C];
    void* member_17c;
    void* member_180;
};
} // namespace

extern "C" void fn_02520d40(void* object, unsigned int value) {
    if (fn_0348609c((int)((Object*)object)->member_180) != value) {
        fn_03489294(((Object*)object)->member_180, value);
    }
    if (fn_0348609c((int)((Object*)object)->member_17c) != value) {
        fn_03489294(((Object*)object)->member_17c, value);
    }
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025235a8(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" bool fn_025235d4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025235e0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025235ec(void* p) { return false; }

extern "C" bool fn_025235f4(void* p) { return false; }

extern "C" bool fn_025235fc(void* p) { return true; }

extern "C" bool fn_02523604(void* p) { return false; }

extern "C" bool fn_0252360c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02523624(const void* object) {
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
    unsigned char storage[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_0252362c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0252364c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02523654(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_02523664(void* p) { return (char*)p + 16; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b690, data_1048b68c, data_100d60d8, Token,
                            data_10485ed8, data_10486e88, data_100d60c8, Token, data_10485ed0,
                            data_10486d38, data_100d60b8);

extern "C" bool fn_0252366c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
