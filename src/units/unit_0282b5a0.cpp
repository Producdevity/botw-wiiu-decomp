#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_028249c8(void* object, unsigned flags);

extern "C" void fn_0282af60(void* object, unsigned flags) {
    teardown::destroy<fn_028249c8, 0, 0>(object, flags);
}

extern "C" bool fn_0282b7c8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0282b7d4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0282b7e0(void* p) { return false; }

extern "C" bool fn_0282b7e8(void* p) { return false; }

extern "C" bool fn_0282b7f0(void* p) { return true; }

extern "C" bool fn_0282b7f8(void* p) { return false; }

extern "C" bool fn_0282b800(void* p) { return false; }

extern "C" bool fn_0282b808(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0282b820(const void* object) {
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

extern "C" void* fn_0282b828(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0282b848(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0282b850(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d410, data_1048d414, data_1013fe58, Pointer,
                            data_1048d3f8, data_1048d3fc, data_1013fe28, Pointer, data_10485ed8,
                            data_10486e88, data_1013fe18, Pointer, data_10485ed0, data_10486d38,
                            data_1013fe08);

extern "C" bool fn_0282b85c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
