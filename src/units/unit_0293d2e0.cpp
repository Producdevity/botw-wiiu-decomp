#include "botw/runtime_type_chain.h"

extern "C" bool fn_0293bd0c(void* p) { return false; }

extern "C" bool fn_0293bd14(void* p) { return false; }

typedef int s32;

extern "C" void fn_0339bd38(void*, void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1016b830;

extern "C" s32 data_1016b838;

extern "C" void fn_0293cd58(void** object) {
    struct {
        const void* f8;
        const void* fC;
    } sp;

    sp.fC = &data_10263910;
    sp.f8 = &data_1016b830;
    fn_0339bd38(*object, &sp.f8);
    fn_037b8284(object, &data_1016b838, 0);
}

extern "C" bool fn_0293dc8c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0293dc98(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0293dca4(void* p) { return false; }

extern "C" bool fn_0293dcac(void* p) { return false; }

extern "C" bool fn_0293dcb4(void* p) { return true; }

extern "C" bool fn_0293dcbc(void* p) { return false; }

extern "C" bool fn_0293dcc4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0293dcdc(const void* object) {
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
    unsigned char storage[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_0293dce4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0293dd04(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0293dd0c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0293dd18(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e0a8, data_1048e0ac, data_1016b564, Token,
                            data_10485ed8, data_10486e88, data_1016b554, Token, data_10485ed0,
                            data_10486d38, data_1016b544);

extern "C" bool fn_0293dd5c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
