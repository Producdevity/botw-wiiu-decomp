#include "botw/runtime_type_chain.h"

extern "C" bool fn_02833570(void* p) { return true; }

extern "C" bool fn_02833fd4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02833fe0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02833fec(void* p) { return false; }

extern "C" bool fn_02833ff4(void* p) { return false; }

extern "C" bool fn_02833ffc(void* p) { return true; }

extern "C" bool fn_02834004(void* p) { return false; }

extern "C" bool fn_0283400c(void* p) { return false; }

extern "C" bool fn_02834014(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0283402c(const void* object) {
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

extern "C" void* fn_02834034(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02834054(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0283405c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02834068(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d4bc, data_1048d4c0, data_101412e8, Pointer,
                            data_1048b1d4, data_1048b1d8, data_10141290, Pointer, data_10485ed8,
                            data_10486e88, data_10141280, Pointer, data_10485ed0, data_10486d38,
                            data_10141270);

extern "C" bool fn_02834070(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
