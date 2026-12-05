#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100f5fe8[];

extern "C" void* fn_0260a268(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100f5fe8;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0260a2cc(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0260a320(void*, void*) { return true; }

extern "C" void fn_0260a3ec(void*) {}

extern "C" unsigned data_104d66d8;

extern "C" float data_104d66dc;

extern "C" float data_104d66e0;

extern "C" unsigned data_104d66e4;

extern "C" const float data_100f5fe0;

extern "C" const float data_100f5fe4;

extern "C" void fn_0260a3f4() {
    data_104d66d8 = 0;
    data_104d66dc = data_100f5fe0;
    data_104d66e0 = data_100f5fe4;
    data_104d66e4 = 0x8004efu;
}

extern "C" bool fn_0260a434(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0260a440(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0260a44c(void*) { return false; }

extern "C" bool fn_0260a454(void*) { return false; }

extern "C" bool fn_0260a45c(void* p) { return true; }

extern "C" bool fn_0260a464(void* p) { return false; }

extern "C" bool fn_0260a46c(void* p) { return false; }

extern "C" bool fn_0260a474(void*) { return true; }

extern "C" void fn_0260a47c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0260a48c(const void* object) {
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

extern "C" void* fn_0260a494(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0260a4b4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0260a4bc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bf4c, data_1048bf50, data_100f5fb4, Token,
                            data_10485ed8, data_10486e88, data_100f5fa4, Token, data_10485ed0,
                            data_10486d38, data_100f5f94);

extern "C" bool fn_0260a4c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
