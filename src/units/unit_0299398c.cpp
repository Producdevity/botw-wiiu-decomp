#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_026b3658(void*, const void*);

extern "C" unsigned char data_10175bb0[];

extern "C" void* fn_02993648(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(128);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_026b3658(storage, a);
    *(const void**)((char*)storage + 12) = data_10175bb0;
    *(unsigned*)((char*)storage + 124) = 0;
    return storage;
}

extern "C" void fn_026b3778(void* object, unsigned flags);

extern "C" void fn_029936b4(void* object, unsigned flags) {
    teardown::destroy<fn_026b3778, 0, 0>(object, flags);
}

extern "C" bool fn_02993bb4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02993bc0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02993bcc(void* p) { return false; }

extern "C" bool fn_02993bd4(void* p) { return false; }

extern "C" bool fn_02993bdc(void* p) { return true; }

extern "C" bool fn_02993be4(void* p) { return false; }

extern "C" bool fn_02993bec(void* p) { return false; }

extern "C" bool fn_02993bf4(void* p) { return true; }

extern "C" unsigned fn_02993c0c(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_02993c14(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02993c34(void* p) { return false; }

extern "C" bool fn_02993c48(void* p) { return true; }

extern "C" bool fn_02993c50(void* p) { return true; }

extern "C" unsigned fn_02993c58(void* p) { return *(unsigned*)((char*)p + 92); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048e350, data_1048e354, data_10175b28, Pointer,
                            data_1048b2b4, data_1048b2b8, data_10175b18, Pointer, data_10485ed8,
                            data_10486e88, data_10175b08, Pointer, data_10485ed0, data_10486d38,
                            data_10175af8);

extern "C" bool fn_02993c60(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
