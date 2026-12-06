#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02912d04(void* p) { return false; }

extern "C" bool fn_02912d0c(void* p) { return false; }

extern "C" bool fn_02912d14(void* p) { return false; }

extern "C" bool fn_02912d1c(void* p) { return false; }

extern "C" void fn_02912918(void* object, unsigned flags);

extern "C" void fn_02912db4(void* object, unsigned flags) {
    teardown::destroy<fn_02912918, 0, 0>(object, flags);
}

extern "C" float fn_02912eb4(void*);

namespace {
struct Object {
    char unknown_0[0x20];
    float* limit;
};
} // namespace

extern "C" int fn_02912fac(void* object) {
    int result = !(fn_02912eb4(object) > *((Object*)object)->limit);
    return result;
}

extern "C" bool fn_0291354c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02913558(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02913564(void* p) { return false; }

extern "C" bool fn_0291356c(void* p) { return false; }

extern "C" bool fn_02913574(void* p) { return true; }

extern "C" bool fn_0291357c(void* p) { return false; }

extern "C" bool fn_02913584(void* p) { return false; }

extern "C" bool fn_0291358c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_029135a4(const void* object) {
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

extern "C" void* fn_029135ac(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_029135cc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029135d4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048dd7c, data_1048dd80, data_10162cf0, Pointer,
                            data_1048dd74, data_1048dd78, data_10162ce0, Pointer, data_10485ed8,
                            data_10486e88, data_10162cd0, Pointer, data_10485ed0, data_10486d38,
                            data_10162cc0);

extern "C" bool fn_029135e4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
