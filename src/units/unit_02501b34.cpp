#include "botw/runtime_type_chain.h"

extern "C" void* fn_02501624(void* p) { return (char*)p + 16; }

extern "C" bool fn_02501b9c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02501ba8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02501bb4(void* p) { return false; }

extern "C" bool fn_02501bbc(void* p) { return true; }

extern "C" bool fn_02501bc4(void* p) { return false; }

extern "C" bool fn_02501bcc(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02501be0(const void* object) {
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
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_02501be8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02501c08(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02501c10(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b500, data_1048b504, data_100d1480, Pointer,
                            data_1048b4f8, data_1048b4fc, data_100d1450, Pointer, data_10485ed8,
                            data_10486e88, data_100d1440, Pointer, data_10485ed0, data_10486d38,
                            data_100d1430);

extern "C" bool fn_02501c1c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
