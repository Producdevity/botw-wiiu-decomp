#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_024f8ab0(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void* fn_02501d20(void*, const void*);

extern "C" unsigned char data_100cf930[];

extern "C" void* fn_024f8af0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(72);
        if (!storage)
            return storage;
    }
    fn_02501d20(storage, arg);
    *(const void**)((char*)storage + 12) = data_100cf930;
    return storage;
}

extern "C" void fn_02501de8(void* object, unsigned flags);

extern "C" void fn_024f8b54(void* object, unsigned flags) {
    teardown::destroy<fn_02501de8, 0, 0>(object, flags);
}

extern "C" bool fn_024f9108(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024f9114(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024f9120(void*) { return false; }

extern "C" bool fn_024f9128(void*) { return false; }

extern "C" bool fn_024f9130(void* p) { return true; }

extern "C" bool fn_024f9138(void* p) { return false; }

extern "C" bool fn_024f9140(void* p) { return false; }

extern "C" bool fn_024f9148(void*) { return true; }

extern "C" void fn_024f9150(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_024f9160(const void* object) {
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

extern "C" void* fn_024f9168(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024f9188(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024f9190(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b478, data_1048b47c, data_100cf8e8, Pointer,
                            data_1048b470, data_1048b474, data_100cf8d8, Pointer, data_10485ed8,
                            data_10486e88, data_100cf8c8, Pointer, data_10485ed0, data_10486d38,
                            data_100cf8b8);

extern "C" bool fn_024f919c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
