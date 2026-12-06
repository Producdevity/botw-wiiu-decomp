#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_025ee058(void* p) { return true; }

extern "C" bool fn_025ee260(void* p) { return true; }

extern "C" unsigned char data_100f1cc0[];

extern "C" unsigned char data_100f1ccc[];

extern "C" unsigned char data_100f1cd8[];

extern "C" unsigned char data_100f1ce4[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

struct EnemySearchHorse {
    unsigned char unknown_0[32];
    void* params[4];
};

extern "C" void fn_025efa80(EnemySearchHorse* self) {
    SafeString key;
    const SafeString* k = &key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_100f1cc0;
    if (true) {
        fn_030e9b44(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100f1ccc;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100f1cd8;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100f1ce4;
    }
    fn_030e9d18(self, &self->params[3], k);
}

extern "C" bool fn_025efd5c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_025eff68(void* p) { return false; }

extern "C" bool fn_025eff70(void* p) { return false; }

extern "C" bool fn_025eff78(void* p) { return true; }

extern "C" bool fn_025eff80(void* p) { return false; }

extern "C" bool fn_025eff88(void* p) { return false; }

extern "C" bool fn_025eff90(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025f00f4(const void* object) {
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

extern "C" void* fn_025f00fc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025f011c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025f0124(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048be2c, data_1048be30, data_100f1ba8, Token,
                            data_10485ed8, data_10486e88, data_100f1b98, Token, data_10485ed0,
                            data_10486d38, data_100f1b88);

extern "C" bool fn_025f0130(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
