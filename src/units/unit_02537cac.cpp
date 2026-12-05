#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02537ac4(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0273c8d4(void*, const void*);

extern "C" unsigned char data_100d8708[];

extern "C" void* fn_02537acc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(128);
        if (!storage)
            return storage;
    }
    fn_0273c8d4(storage, arg);
    *(const void**)((char*)storage + 12) = data_100d8708;
    return storage;
}

extern "C" void fn_0273c9e4(void* object, unsigned flags);

extern "C" void fn_02537b30(void* object, unsigned flags) {
    teardown::destroy<fn_0273c9e4, 0, 0>(object, flags);
}

extern "C" bool fn_02537d00(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02537d0c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02537d18(void*) { return false; }

extern "C" bool fn_02537d20(void*) { return false; }

extern "C" bool fn_02537d28(void* p) { return true; }

extern "C" bool fn_02537d30(void* p) { return false; }

extern "C" bool fn_02537d38(void* p) { return false; }

extern "C" bool fn_02537d40(void*) { return true; }

extern "C" void fn_02537d48(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02537d58(const void* object) {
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

extern "C" void* fn_02537d60(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02537d80(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02537d88(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b744, data_1048b748, data_100d86f0, Pointer,
                            data_1048b73c, data_1048b740, data_100d86e0, Pointer, data_10485ed8,
                            data_10486e88, data_100d86d0, Pointer, data_10485ed0, data_10486d38,
                            data_100d86c0);

extern "C" bool fn_02537d94(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
