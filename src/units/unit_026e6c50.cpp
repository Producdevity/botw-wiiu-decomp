#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_024d18dc(void*, const void*);

extern "C" unsigned char data_101173d0[];

extern "C" void* fn_026e6af8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(220);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_024d18dc(storage, a);
    *(const void**)((char*)storage + 12) = data_101173d0;
    *(unsigned char*)((char*)storage + 216) = 1;
    return storage;
}

extern "C" void fn_024d1a78(void* object, unsigned flags);

extern "C" void fn_026e6b64(void* object, unsigned flags) {
    teardown::destroy<fn_024d1a78, 0, 0>(object, flags);
}

extern "C" unsigned data_104df124;

extern "C" float data_104df128;

extern "C" float data_104df12c;

extern "C" unsigned data_104df130;

extern "C" const float data_101173c8;

extern "C" const float data_101173cc;

extern "C" void fn_026e6c50() {
    data_104df124 = 0;
    data_104df128 = data_101173c8;
    data_104df12c = data_101173cc;
    data_104df130 = 0x8004efu;
}

extern "C" bool fn_026e6c90(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026e6c9c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026e6ca8(void*) { return false; }

extern "C" bool fn_026e6cb0(void*) { return false; }

extern "C" bool fn_026e6cb8(void* p) { return true; }

extern "C" bool fn_026e6cc0(void* p) { return false; }

extern "C" bool fn_026e6cc8(void* p) { return false; }

extern "C" bool fn_026e6cd0(void*) { return true; }

extern "C" void fn_026e6cd8(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026e6ce8(const void* object) {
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

extern "C" void* fn_026e6cf0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026e6d10(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026e6d18(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048c7c4, data_1048c7c8, data_101173b0, Pointer,
                            data_1048b2a8, data_1048b2a4, data_101173a0, Pointer, data_1048b2a0,
                            data_1048b29c, data_10117390, Token, data_10485ed8, data_10486e88,
                            data_10117380, Token, data_10485ed0, data_10486d38, data_10117370);

extern "C" bool fn_026e6d24(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
