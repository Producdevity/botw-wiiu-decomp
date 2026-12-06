#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

typedef unsigned char u8;

typedef int s32;

extern "C" void fn_028d8bd8(void*);

extern "C" int fn_0378c7b0(void*);

extern "C" void fn_0378c840(void*);

namespace {
struct Object {
    char unknown_0[0x38];
    s32 handle;
    u8 valid;
};
} // namespace

extern "C" void fn_028d8dfc(void* object) {
    if (((Object*)object)->handle != 0 || ((Object*)object)->valid != 0) {
        if (fn_0378c7b0((char*)object + 0x38) != 0) {
            fn_0378c840((char*)object + 0x38);
            fn_028d8bd8(object);
        }
    } else {
        fn_028d8bd8(object);
    }
}

extern "C" bool fn_028d9b44(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_028d9b88(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_028d9cfc(void* p) { return false; }

extern "C" bool fn_028d9d04(void* p) { return false; }

extern "C" bool fn_028d9d0c(void* p) { return true; }

extern "C" bool fn_028d9d14(void* p) { return false; }

extern "C" bool fn_028d9d1c(void* p) { return false; }

extern "C" bool fn_028d9d24(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028da018(const void* object) {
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

extern "C" void* fn_028da020(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028da040(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028da048(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048db78, data_1048db7c, data_10159e08, Token,
                            data_10485ed8, data_10486e88, data_10159df8, Token, data_10485ed0,
                            data_10486d38, data_10159de8);

extern "C" bool fn_028da054(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
