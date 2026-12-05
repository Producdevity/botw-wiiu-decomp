#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02729994(void*, const void*);

extern "C" unsigned char data_10175e0c[];

extern "C" void* fn_02993e20(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(104);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02729994(storage, a);
    *(const void**)((char*)storage + 12) = data_10175e0c;
    *(unsigned*)((char*)storage + 96) = 0;
    *(unsigned char*)((char*)storage + 100) = 0;
    return storage;
}

extern "C" void fn_02729a94(void* object, unsigned flags);

extern "C" void fn_02993e90(void* object, unsigned flags) {
    teardown::destroy<fn_02729a94, 0, 0>(object, flags);
}

extern "C" bool fn_02994368(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02994374(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02994380(void*) { return false; }

extern "C" bool fn_02994388(void*) { return false; }

extern "C" bool fn_02994390(void* p) { return true; }

extern "C" bool fn_02994398(void* p) { return false; }

extern "C" bool fn_029943a0(void* p) { return false; }

extern "C" bool fn_029943a8(void*) { return true; }

extern "C" void fn_029943b0(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_029943c0(const void* object) {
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

extern "C" void* fn_029943c8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_029943e8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029943f0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048e368, data_1048e36c, data_10175d88, Pointer,
                            data_1048c928, data_1048c92c, data_10175d78, Pointer, data_10485ed8,
                            data_10486e88, data_10175d68, Pointer, data_10485ed0, data_10486d38,
                            data_10175d58);

extern "C" bool fn_029943fc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
