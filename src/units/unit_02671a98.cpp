#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10105af8[];

extern "C" void* fn_02671524(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_10105af8;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" bool fn_02671594(void*, void*) { return true; }

extern "C" unsigned data_104dab8c;

extern "C" float data_104dab90;

extern "C" float data_104dab94;

extern "C" unsigned data_104dab98;

extern "C" const float data_10105af0;

extern "C" const float data_10105af4;

extern "C" void fn_02671a98() {
    data_104dab8c = 0;
    data_104dab90 = data_10105af0;
    data_104dab94 = data_10105af4;
    data_104dab98 = 0x8004efu;
}

extern "C" bool fn_02671ad8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02671b1c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02671c90(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02671c9c(void*) { return false; }

extern "C" bool fn_02671ca4(void*) { return false; }

extern "C" bool fn_02671cac(void* p) { return true; }

extern "C" bool fn_02671cb4(void* p) { return false; }

extern "C" bool fn_02671cbc(void* p) { return false; }

extern "C" bool fn_02671cc4(void*) { return true; }

extern "C" void fn_02671ccc(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02671fb8(const void* object) {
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

extern "C" void* fn_02671fc0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02671fe0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02671fe8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c324, data_1048c328, data_10105a78, Token,
                            data_10485ed8, data_10486e88, data_10105a68, Token, data_10485ed0,
                            data_10486d38, data_10105a58);

extern "C" bool fn_02671ff4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_026720b0(void*) {}
