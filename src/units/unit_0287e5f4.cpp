#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0287db00(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0287db54(void* p) { return true; }

extern "C" float data_1014c818;

extern "C" int fn_0287db9c(void*);

extern "C" int fn_0287de0c(void*);

namespace {
struct Object {
    char unknown_0[0x34];
    float value;
};
} // namespace

extern "C" int fn_0287deb8(void* object) {
    if (!(((Object*)object)->value > data_1014c818) && fn_0287db9c(object) == 0) {
        return fn_0287de0c(object);
    }
    return 0;
}

extern "C" unsigned char data_1014c898[];

extern "C" unsigned char data_1014c8a4[];

extern "C" unsigned char data_1014c8b4[];

extern "C" unsigned char data_1014c888[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct SandwormBattle {
    unsigned char unknown_0[32];
    void* params[4];
};

extern "C" void fn_0287e540(SandwormBattle* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_1014c898;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1014c8a4;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1014c8b4;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1014c888;
    }
    fn_030e9be0(self, &self->params[3], &key);
}

extern "C" bool fn_0287e81c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0287e990(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0287e99c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0287e9a8(void* p) { return false; }

extern "C" bool fn_0287e9b0(void* p) { return false; }

extern "C" bool fn_0287e9b8(void* p) { return true; }

extern "C" bool fn_0287e9c0(void* p) { return false; }

extern "C" bool fn_0287e9c8(void* p) { return false; }

extern "C" bool fn_0287e9d0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0287eb34(const void* object) {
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

extern "C" void* fn_0287eb3c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0287eb5c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0287eb64(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d828, data_1048d82c, data_1014c7f4, Token,
                            data_10485ed8, data_10486e88, data_1014c7e4, Token, data_10485ed0,
                            data_10486d38, data_1014c7d4);

extern "C" bool fn_0287eb70(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
