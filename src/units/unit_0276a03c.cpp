#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10128fb8[];

extern "C" void* fn_02769e3c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10128fb8;
    return storage;
}

extern "C" bool fn_02769ea0(void*, void*) { return true; }

extern "C" void fn_0276a034(void*) {}

extern "C" unsigned data_104e36dc;

extern "C" float data_104e36e0;

extern "C" float data_104e36e4;

extern "C" unsigned data_104e36e8;

extern "C" const float data_10128fb0;

extern "C" const float data_10128fb4;

extern "C" void fn_0276a03c() {
    data_104e36dc = 0;
    data_104e36e0 = data_10128fb0;
    data_104e36e4 = data_10128fb4;
    data_104e36e8 = 0x8004efu;
}

extern "C" bool fn_0276a07c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0276a088(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0276a094(void*) { return false; }

extern "C" bool fn_0276a09c(void*) { return false; }

extern "C" bool fn_0276a0a4(void* p) { return true; }

extern "C" bool fn_0276a0ac(void* p) { return false; }

extern "C" bool fn_0276a0b4(void* p) { return false; }

extern "C" bool fn_0276a0bc(void*) { return true; }

extern "C" void fn_0276a0c4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0276a0d4(const void* object) {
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

extern "C" void* fn_0276a0dc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0276a0fc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0276a104(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ccb4, data_1048ccb8, data_10128f80, Token,
                            data_10485ed8, data_10486e88, data_10128f70, Token, data_10485ed0,
                            data_10486d38, data_10128f60);

extern "C" bool fn_0276a110(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
