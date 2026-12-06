#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_029159f0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02915a44(void*, void*) { return true; }

extern "C" void fn_02915c00(void*) {}

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" unsigned char data_10163a8c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02915c04(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10163a8c;
    }
    fn_030ea03c(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104f0f28;

extern "C" float data_104f0f2c;

extern "C" float data_104f0f30;

extern "C" unsigned data_104f0f34;

extern "C" const float data_10163a98;

extern "C" const float data_10163a9c;

extern "C" void fn_02915c44() {
    data_104f0f28 = 0;
    data_104f0f2c = data_10163a98;
    data_104f0f30 = data_10163a9c;
    data_104f0f34 = 0x8004efu;
}

extern "C" bool fn_02915c84(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02915c90(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02915c9c(void*) { return false; }

extern "C" bool fn_02915ca4(void*) { return false; }

extern "C" bool fn_02915cac(void* p) { return true; }

extern "C" bool fn_02915cb4(void* p) { return false; }

extern "C" bool fn_02915cbc(void* p) { return false; }

extern "C" bool fn_02915cc4(void*) { return true; }

extern "C" void fn_02915ccc(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02915cdc(const void* object) {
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

extern "C" void* fn_02915ce4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02915d04(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02915d0c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ddbc, data_1048ddc0, data_10163a58, Token,
                            data_10485ed8, data_10486e88, data_10163a48, Token, data_10485ed0,
                            data_10486d38, data_10163a38);

extern "C" bool fn_02915d18(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
