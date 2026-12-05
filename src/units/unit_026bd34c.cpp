#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10110320[];

extern "C" void* fn_026bcfec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10110320;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026bd050(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_026bd0a4(void*, void*) { return true; }

extern "C" void fn_026bd344(void*) {}

extern "C" unsigned data_104de2cc;

extern "C" float data_104de2d0;

extern "C" float data_104de2d4;

extern "C" unsigned data_104de2d8;

extern "C" const float data_10110318;

extern "C" const float data_1011031c;

extern "C" void fn_026bd34c() {
    data_104de2cc = 0;
    data_104de2d0 = data_10110318;
    data_104de2d4 = data_1011031c;
    data_104de2d8 = 0x8004efu;
}

extern "C" bool fn_026bd38c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026bd398(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026bd3a4(void*) { return false; }

extern "C" bool fn_026bd3ac(void*) { return false; }

extern "C" bool fn_026bd3b4(void* p) { return true; }

extern "C" bool fn_026bd3bc(void* p) { return false; }

extern "C" bool fn_026bd3c4(void* p) { return false; }

extern "C" bool fn_026bd3cc(void*) { return true; }

extern "C" void fn_026bd3d4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026bd3e4(const void* object) {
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

extern "C" void* fn_026bd3ec(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026bd40c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026bd414(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c5cc, data_1048c5d0, data_10110288, Token,
                            data_10485ed8, data_10486e88, data_10110278, Token, data_10485ed0,
                            data_10486d38, data_10110268);

extern "C" bool fn_026bd420(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
