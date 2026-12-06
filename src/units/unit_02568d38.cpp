#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_025691c4(void* object, unsigned flags);

extern "C" void fn_02566f74(void* object, unsigned flags) {
    teardown::destroy<fn_025691c4, 0, 0>(object, flags);
}

extern "C" void fn_030e9a80(int, int);

extern "C" void fn_02567164(int value) { fn_030e9a80(value, 0); }

typedef int s32;

extern "C" int fn_02566fc8(void);

extern "C" int fn_0313ab34(void);

extern "C" s32 fn_025686b0(void) {
    if ((fn_02566fc8() == 0) || (fn_0313ab34() != 0)) {
        return 0;
    }
    return 1;
}

extern "C" bool fn_02568e98(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02568ea4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02568eb0(void* p) { return false; }

extern "C" bool fn_02568eb8(void* p) { return false; }

extern "C" bool fn_02568ec0(void* p) { return true; }

extern "C" bool fn_02568ec8(void* p) { return false; }

extern "C" bool fn_02568ed0(void* p) { return true; }

extern "C" unsigned fn_02568ee8(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_02568ef0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02568f10(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ba7c, data_1048ba78, data_100e1658, Pointer,
                            data_1048ba74, data_1048ba70, data_100e1648, Pointer, data_1048b1a4,
                            data_1048b1a8, data_100e1628, Token, data_10485ed8, data_10486e88,
                            data_100e1618, Token, data_10485ed0, data_10486d38, data_100e1608);

extern "C" bool fn_02568f2c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
