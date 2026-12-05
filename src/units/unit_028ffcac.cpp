#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1015f308[];

extern "C" void* fn_028ffb9c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_1015f308;
    return storage;
}

extern "C" unsigned data_104f0004;

extern "C" float data_104f0008;

extern "C" float data_104f000c;

extern "C" unsigned data_104f0010;

extern "C" const float data_1015f300;

extern "C" const float data_1015f304;

extern "C" void fn_028ffcac() {
    data_104f0004 = 0;
    data_104f0008 = data_1015f300;
    data_104f000c = data_1015f304;
    data_104f0010 = 0x8004efu;
}

extern "C" bool fn_028ffcec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028ffcf8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028ffd04(void*) { return false; }

extern "C" bool fn_028ffd0c(void*) { return false; }

extern "C" bool fn_028ffd14(void* p) { return true; }

extern "C" bool fn_028ffd1c(void*, void*) { return true; }

extern "C" void fn_028ffd24(void*) {}

extern "C" bool fn_028ffd2c(void* p) { return false; }

extern "C" bool fn_028ffd34(void*) { return true; }

extern "C" void fn_028ffd3c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_028ffd4c(const void* object) {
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

extern "C" void* fn_028ffd54(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028ffd74(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028ffd7c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dca4, data_1048dca8, data_1015f2e8, Token,
                            data_10485ed8, data_10486e88, data_1015f2d8, Token, data_10485ed0,
                            data_10486d38, data_1015f2c8);

extern "C" bool fn_028ffd88(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
