#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0250c71c(void*, const void*);

extern "C" unsigned char data_100d33e0[];

extern "C" void* fn_0250cafc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(52);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0250c71c(storage, a);
    *(const void**)((char*)storage + 12) = data_100d33e0;
    *(unsigned*)((char*)storage + 48) = 0;
    return storage;
}

extern "C" void fn_0250c780(void* object, unsigned flags);

extern "C" void fn_0250cb68(void* object, unsigned flags) {
    teardown::destroy<fn_0250c780, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_0250c8b8(void*);

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100d33a8;

namespace {
struct Object {
    char padding_30[0x30];
    char member;
};
} // namespace

extern "C" void fn_0250cc00(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_0250c8b8(object);
    registration.second = &data_10263910;
    registration.first = &data_100d33a8;
    fn_030ea23c(object, &((Object*)object)->member, &registration.first);
}

extern "C" bool fn_0250ce4c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0250ce58(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0250ce64(void*) { return false; }

extern "C" bool fn_0250ce6c(void*) { return false; }

extern "C" bool fn_0250ce74(void* p) { return true; }

extern "C" bool fn_0250ce7c(void* p) { return false; }

extern "C" bool fn_0250ce84(void* p) { return false; }

extern "C" bool fn_0250ce8c(void*) { return true; }

extern "C" void fn_0250ce94(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0250cea4(const void* object) {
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

extern "C" void* fn_0250ceac(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0250cecc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0250ced4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048b5a0, data_1048b5a4, data_100d3398, Pointer,
                            data_1048b598, data_1048b59c, data_100d3388, Pointer, data_1048b590,
                            data_1048b594, data_100d3378, Token, data_10485ed8, data_10486e88,
                            data_100d3368, Token, data_10485ed0, data_10486d38, data_100d3358);

extern "C" bool fn_0250cee0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
