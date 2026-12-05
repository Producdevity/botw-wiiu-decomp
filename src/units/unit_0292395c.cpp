#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10166adc[];

extern "C" void* fn_0292321c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_10166adc;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02923288(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_029232dc(void*, void*) { return true; }

extern "C" void fn_029237f0(void*) {}

extern "C" unsigned data_104f17d8;

extern "C" float data_104f17dc;

extern "C" float data_104f17e0;

extern "C" unsigned data_104f17e4;

extern "C" const float data_10166ad4;

extern "C" const float data_10166ad8;

extern "C" void fn_0292395c() {
    data_104f17d8 = 0;
    data_104f17dc = data_10166ad4;
    data_104f17e0 = data_10166ad8;
    data_104f17e4 = 0x8004efu;
}

extern "C" bool fn_0292399c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_029239e0(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02923b54(void*) { return false; }

extern "C" bool fn_02923b5c(void*) { return false; }

extern "C" bool fn_02923b64(void* p) { return true; }

extern "C" bool fn_02923b6c(void* p) { return false; }

extern "C" bool fn_02923b74(void* p) { return false; }

extern "C" bool fn_02923b7c(void*) { return true; }

extern "C" void fn_02923b84(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02923fbc(const void* object) {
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

extern "C" void* fn_02923fc4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02923fe4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02923fec(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dec4, data_1048dec8, data_10166a5c, Token,
                            data_10485ed8, data_10486e88, data_10166a4c, Token, data_10485ed0,
                            data_10486d38, data_10166a3c);

extern "C" bool fn_02923ff8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
