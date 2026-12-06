#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_026dc51c(void* object, unsigned flags);

extern "C" void fn_0257566c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_026dc51c, 0, 0>(object, release_flags);
}

extern "C" const float data_100e3870;

extern "C" bool fn_025758f0(void* p) {
    return *(float*)(*(char**)((char*)p + 56) + 0) > data_100e3870;
}

extern "C" bool fn_02577014(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02577020(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0257702c(void* p) { return false; }

extern "C" bool fn_02577034(void* p) { return false; }

extern "C" bool fn_0257703c(void* p) { return true; }

extern "C" bool fn_02577044(void* p) { return false; }

extern "C" bool fn_0257704c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02577064(const void* object) {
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

extern "C" void* fn_0257706c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0257708c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02577094(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048baf0, data_1048baec, data_100e3810, Pointer,
                            data_1048b214, data_1048b218, data_100e3800, Pointer, data_10485ed8,
                            data_10486e88, data_100e37f0, Pointer, data_10485ed0, data_10486d38,
                            data_100e37e0);

extern "C" bool fn_025770a0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
