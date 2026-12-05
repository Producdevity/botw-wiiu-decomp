#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100fadb8[];

extern "C" void* fn_0262ac60(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100fadb8;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0262acc4(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0262ad18(void*, void*) { return true; }

extern "C" void fn_0262ae08(void*) {}

extern "C" unsigned data_104d78b4;

extern "C" float data_104d78b8;

extern "C" float data_104d78bc;

extern "C" unsigned data_104d78c0;

extern "C" const float data_100fadb0;

extern "C" const float data_100fadb4;

extern "C" void fn_0262ae10() {
    data_104d78b4 = 0;
    data_104d78b8 = data_100fadb0;
    data_104d78bc = data_100fadb4;
    data_104d78c0 = 0x8004efu;
}

extern "C" bool fn_0262ae50(void*) { return false; }

extern "C" bool fn_0262ae58(void*) { return false; }

extern "C" bool fn_0262ae60(void* p) { return true; }

extern "C" bool fn_0262ae68(void* p) { return false; }

extern "C" bool fn_0262ae70(void* p) { return false; }

extern "C" bool fn_0262ae78(void*) { return true; }

extern "C" void fn_0262ae80(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0262ae90(const void* object) {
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

extern "C" void* fn_0262ae98(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0262aeb8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0262aec0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c08c, data_1048c090, data_100fad48, Token,
                            data_10485ed8, data_10486e88, data_100fad38, Token, data_10485ed0,
                            data_10486d38, data_100fad28);

extern "C" bool fn_0262aecc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
