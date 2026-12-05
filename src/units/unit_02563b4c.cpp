#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02563a58(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025633dc(void*, const void*);

extern "C" unsigned char data_100e0a0c[];

extern "C" void* fn_02563a64(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_025633dc(storage, arg);
    *(const void**)((char*)storage + 12) = data_100e0a0c;
    return storage;
}

extern "C" void fn_02563440(void* object, unsigned flags);

extern "C" void fn_02563ac8(void* object, unsigned flags) {
    teardown::destroy<fn_02563440, 0, 0>(object, flags);
}

extern "C" unsigned data_104d0da0;

extern "C" float data_104d0da4;

extern "C" float data_104d0da8;

extern "C" unsigned data_104d0dac;

extern "C" const float data_100e0a04;

extern "C" const float data_100e0a08;

extern "C" void fn_02563b4c() {
    data_104d0da0 = 0;
    data_104d0da4 = data_100e0a04;
    data_104d0da8 = data_100e0a08;
    data_104d0dac = 0x8004efu;
}

extern "C" bool fn_02563b8c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02563b98(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02563ba4(void*) { return false; }

extern "C" bool fn_02563bac(void*) { return false; }

extern "C" bool fn_02563bb4(void* p) { return true; }

extern "C" bool fn_02563bbc(void* p) { return false; }

extern "C" bool fn_02563bc4(void* p) { return false; }

extern "C" bool fn_02563bcc(void*) { return true; }

extern "C" void fn_02563bd4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02563be4(const void* object) {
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

extern "C" void* fn_02563bec(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02563c0c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02563c14(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02563c20(const unsigned char*) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048ba08, data_1048ba0c, data_100e09ec, Pointer,
                            data_1048b804, data_1048b808, data_100e09dc, Pointer, data_10485ed8,
                            data_10486e88, data_100e09cc, Pointer, data_10485ed0, data_10486d38,
                            data_100e09bc);

extern "C" bool fn_02563c2c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
