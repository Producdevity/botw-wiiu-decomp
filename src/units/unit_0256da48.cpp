#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02579030(void*, const void*);

extern "C" unsigned char data_100e26f0[];

extern "C" void* fn_0256d86c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(356);
        if (!storage)
            return storage;
    }
    fn_02579030(storage, arg);
    *(const void**)((char*)storage + 12) = data_100e26f0;
    return storage;
}

extern "C" void fn_0257937c(void* object, unsigned flags);

extern "C" void fn_0256d8d0(void* object, unsigned flags) {
    teardown::destroy<fn_0257937c, 0, 0>(object, flags);
}

extern "C" bool fn_0256dc70(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0256dc7c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0256dc88(void* p) { return false; }

extern "C" bool fn_0256dc90(void* p) { return false; }

extern "C" bool fn_0256dc98(void* p) { return true; }

extern "C" bool fn_0256dca0(void* p) { return false; }

extern "C" bool fn_0256dca8(void* p) { return true; }

extern "C" unsigned fn_0256dcc0(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_0256dcc8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0256dce8(void* p) { return false; }

extern "C" bool fn_0256dcfc(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048bab0, data_1048bab4, data_100e26a4, Pointer,
                            data_1048baa8, data_1048baac, data_100e2694, Pointer, data_1048b8dc,
                            data_1048b8d8, data_100e2674, Token, data_10485ed8, data_10486e88,
                            data_100e2664, Token, data_10485ed0, data_10486d38, data_100e2654);

extern "C" bool fn_0256dd04(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
