#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_101112fc[];

extern "C" void* fn_026c4180(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_101112fc;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026c41e4(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_026c4238(void*, void*) { return true; }

extern "C" void fn_026c433c(void*) {}

extern "C" unsigned data_104de350;

extern "C" float data_104de354;

extern "C" float data_104de358;

extern "C" unsigned data_104de35c;

extern "C" const float data_101112f4;

extern "C" const float data_101112f8;

extern "C" void fn_026c4344() {
    data_104de350 = 0;
    data_104de354 = data_101112f4;
    data_104de358 = data_101112f8;
    data_104de35c = 0x8004efu;
}

extern "C" bool fn_026c4384(void*) { return false; }

extern "C" bool fn_026c438c(void*) { return false; }

extern "C" bool fn_026c4394(void* p) { return true; }

extern "C" bool fn_026c439c(void* p) { return false; }

extern "C" bool fn_026c43a4(void* p) { return false; }

extern "C" bool fn_026c43ac(void*) { return true; }

extern "C" void fn_026c43b4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026c43c4(const void* object) {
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

extern "C" void* fn_026c43cc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026c43ec(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026c43f4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c614, data_1048c618, data_101112ac, Token,
                            data_10485ed8, data_10486e88, data_1011129c, Token, data_10485ed0,
                            data_10486d38, data_1011128c);

extern "C" bool fn_026c4400(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
