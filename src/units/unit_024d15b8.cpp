#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_024d18dc(void*, const void*);

extern "C" unsigned char data_100c9b20[];

extern "C" void* fn_024d1210(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(216);
        if (!storage)
            return storage;
    }
    fn_024d18dc(storage, arg);
    *(const void**)((char*)storage + 12) = data_100c9b20;
    return storage;
}

extern "C" void fn_024d1a78(void* object, unsigned flags);

extern "C" void fn_024d1274(void* object, unsigned flags) {
    teardown::destroy<fn_024d1a78, 0, 0>(object, flags);
}

extern "C" bool fn_024d1704(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024d1710(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024d171c(void*) { return false; }

extern "C" bool fn_024d1724(void*) { return false; }

extern "C" bool fn_024d172c(void* p) { return true; }

extern "C" bool fn_024d1734(void* p) { return false; }

extern "C" bool fn_024d173c(void* p) { return false; }

extern "C" bool fn_024d1744(void*) { return true; }

extern "C" void fn_024d174c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_024d175c(const void* object) {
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

extern "C" void* fn_024d1764(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024d1784(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024d178c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048b2b0, data_1048b2ac, data_100c9acc, Pointer,
                            data_1048b2a8, data_1048b2a4, data_100c9abc, Pointer, data_1048b2a0,
                            data_1048b29c, data_100c9aac, Token, data_10485ed8, data_10486e88,
                            data_100c9a9c, Token, data_10485ed0, data_10486d38, data_100c9a8c);

extern "C" bool fn_024d179c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
