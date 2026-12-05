#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_scalar.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1011e598;

extern "C" void* fn_037b7cf0(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_027272a4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(60);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = &data_1011e598;
    void* member = (char*)storage + 32;
    if (!member) {
        member = fn_0308e578(28);
        if (!member)
            return storage;
    }
    {
        *(unsigned*)((char*)member + 0) = 0;
        *(unsigned*)((char*)member + 4) = 0;
        *(unsigned*)((char*)member + 8) = 0;
        *(unsigned*)((char*)member + 12) = 0;
        *(unsigned*)((char*)member + 16) = 0;
        *(unsigned*)((char*)member + 20) = 0;
        *(unsigned*)((char*)member + 24) = 0;
    }
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02727340(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02727394(void* p) { return true; }

extern "C" bool fn_02728534(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02728578(void* owner, const unsigned char* input, const void* key) {
    return lookup_copy::store_scalar<4>(owner, input, key);
}

extern "C" bool fn_027286d8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027286e4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027286f0(void* p) { return false; }

extern "C" bool fn_027286f8(void* p) { return false; }

extern "C" bool fn_02728700(void* p) { return true; }

extern "C" bool fn_02728708(void* p) { return false; }

extern "C" bool fn_02728710(void* p) { return false; }

extern "C" bool fn_02728718(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02728a0c(const void* object) {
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

extern "C" void* fn_02728a14(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02728a34(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02728a3c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c904, data_1048c908, data_1011e404, Token,
                            data_10485ed8, data_10486e88, data_1011e3f4, Token, data_10485ed0,
                            data_10486d38, data_1011e3e4);

extern "C" bool fn_02728a48(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
