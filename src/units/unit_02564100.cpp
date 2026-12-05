#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025633dc(void*, const void*);

extern "C" unsigned char data_100e0bb0[];

extern "C" void* fn_02563d28(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_025633dc(storage, arg);
    *(const void**)((char*)storage + 12) = data_100e0bb0;
    return storage;
}

extern "C" void fn_02563440(void* object, unsigned flags);

extern "C" void fn_02563d8c(void* object, unsigned flags) {
    teardown::destroy<fn_02563440, 0, 0>(object, flags);
}

extern "C" bool fn_02564154(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02564160(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0256416c(void*) { return false; }

extern "C" bool fn_02564174(void*) { return false; }

extern "C" bool fn_0256417c(void* p) { return true; }

extern "C" bool fn_02564184(void* p) { return false; }

extern "C" bool fn_0256418c(void* p) { return false; }

extern "C" bool fn_02564194(void*) { return true; }

extern "C" void fn_0256419c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_025641ac(const void* object) {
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

extern "C" void* fn_025641b4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025641d4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025641dc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_025641e8(const unsigned char*) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b80c, data_1048b810, data_100e0b5c, Pointer,
                            data_1048b804, data_1048b808, data_100e0b4c, Pointer, data_10485ed8,
                            data_10486e88, data_100e0b3c, Pointer, data_10485ed0, data_10486d38,
                            data_100e0b2c);

extern "C" bool fn_025641f4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
