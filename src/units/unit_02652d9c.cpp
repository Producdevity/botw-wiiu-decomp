#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0258ca78(void* object, unsigned flags);

extern "C" void fn_02652b80(void* object, unsigned flags) {
    teardown::destroy<fn_0258ca78, 0, 0>(object, flags);
}

extern "C" unsigned data_104d9a14;

extern "C" float data_104d9a18;

extern "C" float data_104d9a1c;

extern "C" unsigned data_104d9a20;

extern "C" const float data_10100a60;

extern "C" const float data_10100a64;

extern "C" void fn_02652d9c() {
    data_104d9a14 = 0;
    data_104d9a18 = data_10100a60;
    data_104d9a1c = data_10100a64;
    data_104d9a20 = 0x8004efu;
}

extern "C" bool fn_02652ddc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02652de8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02652df4(void* p) { return false; }

extern "C" bool fn_02652dfc(void* p) { return false; }

extern "C" bool fn_02652e04(void* p) { return true; }

extern "C" bool fn_02652e0c(void* p) { return false; }

extern "C" bool fn_02652e14(void* p) { return false; }

extern "C" bool fn_02652e1c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02652e34(const void* object) {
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

extern "C" void* fn_02652e3c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02652e5c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02652e64(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c1f0, data_1048c1f4, data_101009e0, Pointer,
                            data_1048bbf0, data_1048bbf4, data_101009d0, Pointer, data_10485ed8,
                            data_10486e88, data_101009c0, Pointer, data_10485ed0, data_10486d38,
                            data_101009b0);

extern "C" bool fn_02652e70(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
