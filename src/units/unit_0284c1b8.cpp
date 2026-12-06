#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0251090c(void* object, unsigned flags);

extern "C" void fn_0284bc1c(void* object, unsigned flags) {
    teardown::destroy<fn_0251090c, 0, 0>(object, flags);
}

extern "C" void fn_025117b8();

extern "C" void fn_0284bf64() { fn_025117b8(); }

extern "C" bool fn_0284c338(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0284c344(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0284c350(void* p) { return false; }

extern "C" bool fn_0284c358(void* p) { return false; }

extern "C" bool fn_0284c360(void* p) { return true; }

extern "C" bool fn_0284c368(void* p) { return false; }

extern "C" bool fn_0284c370(void* p) { return false; }

extern "C" bool fn_0284c378(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0284c390(const void* object) {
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

extern "C" void* fn_0284c398(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0284c3b8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0284c3c0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c368, data_1048c36c, data_10144ff4, Pointer,
                            data_10486e8c, data_10486e90, data_10144fe4, Pointer, data_10485ed8,
                            data_10486e88, data_10144fd4, Pointer, data_10485ed0, data_10486d38,
                            data_10144fc4);

extern "C" bool fn_0284c3d4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
