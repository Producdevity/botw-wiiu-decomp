#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10110994[];

extern "C" void* fn_026c0a58(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10110994;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026c0abc(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_026c0b10(void* p) { return true; }

extern "C" void fn_026c0db4() {}

extern "C" void fn_026c0db8() {}

extern "C" unsigned data_104de2f0;

extern "C" float data_104de2f4;

extern "C" float data_104de2f8;

extern "C" unsigned data_104de2fc;

extern "C" const float data_1011098c;

extern "C" const float data_10110990;

extern "C" void fn_026c0dbc() {
    data_104de2f0 = 0;
    data_104de2f4 = data_1011098c;
    data_104de2f8 = data_10110990;
    data_104de2fc = 0x8004efu;
}

extern "C" bool fn_026c0dfc(void* p) { return false; }

extern "C" bool fn_026c0e04(void* p) { return false; }

extern "C" bool fn_026c0e0c(void* p) { return true; }

extern "C" bool fn_026c0e14(void* p) { return false; }

extern "C" bool fn_026c0e1c(void* p) { return false; }

extern "C" bool fn_026c0e24(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026c0e3c(const void* object) {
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

extern "C" void* fn_026c0e44(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026c0e64(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026c0e6c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c5ec, data_1048c5f0, data_101108fc, Token,
                            data_10485ed8, data_10486e88, data_101108ec, Token, data_10485ed0,
                            data_10486d38, data_101108dc);

extern "C" bool fn_026c0e78(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
