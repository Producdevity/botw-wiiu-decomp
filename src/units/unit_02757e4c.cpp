#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10125008[];

extern "C" void* fn_02757af8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_10125008;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02757b64(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02757bb8(void*, void*) { return true; }

extern "C" void fn_02757e44(void*) {}

extern "C" unsigned data_104e2950;

extern "C" float data_104e2954;

extern "C" float data_104e2958;

extern "C" unsigned data_104e295c;

extern "C" const float data_10125000;

extern "C" const float data_10125004;

extern "C" void fn_02757e4c() {
    data_104e2950 = 0;
    data_104e2954 = data_10125000;
    data_104e2958 = data_10125004;
    data_104e295c = 0x8004efu;
}

extern "C" bool fn_02757e8c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02757e98(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02757ea4(void*) { return false; }

extern "C" bool fn_02757eac(void*) { return false; }

extern "C" bool fn_02757eb4(void* p) { return true; }

extern "C" bool fn_02757ebc(void* p) { return false; }

extern "C" bool fn_02757ec4(void* p) { return false; }

extern "C" bool fn_02757ecc(void*) { return true; }

extern "C" void fn_02757ed4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02757ee4(const void* object) {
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

extern "C" void* fn_02757eec(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02757f0c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02757f14(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bed4, data_1048bed8, data_10124fb0, Token,
                            data_10485ed8, data_10486e88, data_10124fa0, Token, data_10485ed0,
                            data_10486d38, data_10124f90);

extern "C" bool fn_02757f20(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
