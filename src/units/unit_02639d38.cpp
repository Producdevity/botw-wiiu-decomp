#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100fcf1c[];

extern "C" void* fn_02639a60(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100fcf1c;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02639acc(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02639b20(void*, void*) { return true; }

extern "C" void fn_02639d30(void*) {}

extern "C" unsigned data_104d82d0;

extern "C" float data_104d82d4;

extern "C" float data_104d82d8;

extern "C" unsigned data_104d82dc;

extern "C" const float data_100fcf14;

extern "C" const float data_100fcf18;

extern "C" void fn_02639d38() {
    data_104d82d0 = 0;
    data_104d82d4 = data_100fcf14;
    data_104d82d8 = data_100fcf18;
    data_104d82dc = 0x8004efu;
}

extern "C" bool fn_02639d78(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02639d84(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02639d90(void*) { return false; }

extern "C" bool fn_02639d98(void*) { return false; }

extern "C" bool fn_02639da0(void* p) { return true; }

extern "C" bool fn_02639da8(void* p) { return false; }

extern "C" bool fn_02639db0(void* p) { return false; }

extern "C" bool fn_02639db8(void*) { return true; }

extern "C" void fn_02639dc0(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02639dd0(const void* object) {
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

extern "C" void* fn_02639dd8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02639df8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02639e00(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c124, data_1048c128, data_100fce98, Token,
                            data_10485ed8, data_10486e88, data_100fce88, Token, data_10485ed0,
                            data_10486d38, data_100fce78);

extern "C" bool fn_02639e0c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
