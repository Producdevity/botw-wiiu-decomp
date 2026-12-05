#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_027f04ec(void*, const void*);

extern "C" unsigned char data_10160cac[];

extern "C" void* fn_02907718(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(608);
        if (!storage)
            return storage;
    }
    fn_027f04ec(storage, arg);
    *(const void**)((char*)storage + 12) = data_10160cac;
    return storage;
}

extern "C" void fn_027f0bf0(void* object, unsigned flags);

extern "C" void fn_0290777c(void* object, unsigned flags) {
    teardown::destroy<fn_027f0bf0, 0, 0>(object, flags);
}

extern "C" bool fn_02907824(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02907830(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0290783c(void* p) { return false; }

extern "C" bool fn_02907844(void* p) { return false; }

extern "C" bool fn_0290784c(void* p) { return true; }

extern "C" bool fn_02907854(void* p) { return false; }

extern "C" bool fn_0290785c(void* p) { return true; }

extern "C" unsigned fn_02907874(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_0290787c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0290789c(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048dd14, data_1048dd18, data_10160c94, Pointer,
                            data_1048b1a4, data_1048b1a8, data_10160c84, Pointer, data_10485ed8,
                            data_10486e88, data_10160c74, Pointer, data_10485ed0, data_10486d38,
                            data_10160c64);

extern "C" bool fn_029078b8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
