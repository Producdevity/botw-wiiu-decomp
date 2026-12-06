#include "botw/runtime_type_chain.h"

extern "C" bool fn_0280fbe8(void* p) { return true; }

extern "C" bool fn_0281010c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02810118(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02810124(void* p) { return false; }

extern "C" bool fn_0281012c(void* p) { return false; }

extern "C" bool fn_02810134(void* p) { return true; }

extern "C" bool fn_0281013c(void* p) { return false; }

extern "C" bool fn_02810144(void* p) { return false; }

extern "C" bool fn_0281014c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02810164(const void* object) {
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

extern "C" void* fn_0281016c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0281018c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02810194(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d2f0, data_1048d2f4, data_1013c44c, Pointer,
                            data_1048b6bc, data_1048b6c0, data_1013c43c, Pointer, data_10485ed8,
                            data_10486e88, data_1013c42c, Pointer, data_10485ed0, data_10486d38,
                            data_1013c41c);

extern "C" bool fn_028101a0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
