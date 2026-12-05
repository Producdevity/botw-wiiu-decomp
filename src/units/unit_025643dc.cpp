#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02563d28(void*, const void*);

extern "C" unsigned char data_100e0d38[];

extern "C" void* fn_025642f0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_02563d28(storage, arg);
    *(const void**)((char*)storage + 12) = data_100e0d38;
    return storage;
}

extern "C" void fn_02563d8c(void* object, unsigned flags);

extern "C" void fn_02564354(void* object, unsigned flags) {
    teardown::destroy<fn_02563d8c, 0, 0>(object, flags);
}

extern "C" unsigned data_104d0dc4;

extern "C" float data_104d0dc8;

extern "C" float data_104d0dcc;

extern "C" unsigned data_104d0dd0;

extern "C" const float data_100e0d30;

extern "C" const float data_100e0d34;

extern "C" void fn_025643dc() {
    data_104d0dc4 = 0;
    data_104d0dc8 = data_100e0d30;
    data_104d0dcc = data_100e0d34;
    data_104d0dd0 = 0x8004efu;
}

extern "C" bool fn_0256441c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02564428(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02564434(void*) { return false; }

extern "C" bool fn_0256443c(void*) { return false; }

extern "C" bool fn_02564444(void* p) { return true; }

extern "C" bool fn_0256444c(void* p) { return false; }

extern "C" bool fn_02564454(void* p) { return false; }

extern "C" bool fn_0256445c(void*) { return true; }

extern "C" void fn_02564464(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02564474(const void* object) {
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

extern "C" void* fn_0256447c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0256449c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025644a4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_025644b0(const unsigned char*) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ba10, data_1048ba14, data_100e0d10, Pointer,
                            data_1048b80c, data_1048b810, data_100e0d00, Pointer, data_1048b804,
                            data_1048b808, data_100e0cf0, Token, data_10485ed8, data_10486e88,
                            data_100e0ce0, Token, data_10485ed0, data_10486d38, data_100e0cd0);

extern "C" bool fn_025644bc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
