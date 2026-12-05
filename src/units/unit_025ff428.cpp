#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100f43b0[];

extern "C" void* fn_025fe40c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100f43b0;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025fe478(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" int fn_025fe4cc() { return 1; }

extern "C" void fn_025fec54(void*, int);

extern "C" void fn_025fef10(int value) { fn_025fec54((void*)value, 1); }

extern "C" void fn_025ff1a0(int a0) {}

extern "C" unsigned data_104d5e00;

extern "C" float data_104d5e04;

extern "C" float data_104d5e08;

extern "C" unsigned data_104d5e0c;

extern "C" const float data_100f43a8;

extern "C" const float data_100f43ac;

extern "C" void fn_025ff428() {
    data_104d5e00 = 0;
    data_104d5e04 = data_100f43a8;
    data_104d5e08 = data_100f43ac;
    data_104d5e0c = 0x8004efu;
}

extern "C" bool fn_025ff468(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_025ff4ac(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_025ff620(void*) { return false; }

extern "C" bool fn_025ff628(void*) { return false; }

extern "C" bool fn_025ff630(void* p) { return true; }

extern "C" bool fn_025ff638(void* p) { return false; }

extern "C" bool fn_025ff640(void* p) { return false; }

extern "C" bool fn_025ff648(void*) { return true; }

extern "C" void fn_025ff650(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_025ff93c(const void* object) {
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

extern "C" void* fn_025ff944(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025ff964(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025ff96c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bce0, data_1048bce4, data_100f42e0, Token,
                            data_10485ed8, data_10486e88, data_100f42d0, Token, data_10485ed0,
                            data_10486d38, data_100f42c0);

extern "C" bool fn_025ff978(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
