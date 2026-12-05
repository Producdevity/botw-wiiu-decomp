#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_026d42ec(void*, const void*);

extern "C" unsigned char data_10113a88[];

extern "C" void* fn_026d2b08(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(180);
        if (!storage)
            return storage;
    }
    fn_026d42ec(storage, arg);
    *(const void**)((char*)storage + 12) = data_10113a88;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026d2b6c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_026d2f44(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026d2f50(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026d2f5c(void* p) { return false; }

extern "C" bool fn_026d2f64(void* p) { return false; }

extern "C" bool fn_026d2f6c(void* p) { return true; }

extern "C" bool fn_026d2f74(void* p) { return false; }

extern "C" bool fn_026d2f7c(void* p) { return true; }

extern "C" unsigned fn_026d2f94(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_026d2f9c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026d2fbc(void* p) { return false; }

extern "C" bool fn_026d2fd0(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048c6d4, data_1048c6d8, data_10113a40, Pointer,
                            data_1048b5d0, data_1048b5d4, data_10113a30, Pointer, data_1048b5c8,
                            data_1048b5cc, data_10113a20, Token, data_10485ed8, data_10486e88,
                            data_10113a10, Token, data_10485ed0, data_10486d38, data_10113a00);

extern "C" bool fn_026d2fd8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
