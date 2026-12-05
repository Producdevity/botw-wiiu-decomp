#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100dfe58[];

extern "C" void* fn_02561000(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100dfe58;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02561064(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_025610b8(void*, void*) { return true; }

extern "C" void fn_025611c0(void*) {}

extern "C" unsigned data_104d0cdc;

extern "C" float data_104d0ce0;

extern "C" float data_104d0ce4;

extern "C" unsigned data_104d0ce8;

extern "C" const float data_100dfe50;

extern "C" const float data_100dfe54;

extern "C" void fn_025611c8() {
    data_104d0cdc = 0;
    data_104d0ce0 = data_100dfe50;
    data_104d0ce4 = data_100dfe54;
    data_104d0ce8 = 0x8004efu;
}

extern "C" bool fn_02561208(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02561214(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02561220(void*) { return false; }

extern "C" bool fn_02561228(void*) { return false; }

extern "C" bool fn_02561230(void* p) { return true; }

extern "C" bool fn_02561238(void* p) { return false; }

extern "C" bool fn_02561240(void* p) { return false; }

extern "C" bool fn_02561248(void*) { return true; }

extern "C" void fn_02561250(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02561260(const void* object) {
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

extern "C" void* fn_02561268(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02561288(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02561290(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b9b0, data_1048b9b4, data_100dfe34, Token,
                            data_10485ed8, data_10486e88, data_100dfe24, Token, data_10485ed0,
                            data_10486d38, data_100dfe14);

extern "C" bool fn_0256129c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
