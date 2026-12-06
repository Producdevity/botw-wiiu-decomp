#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/lookup_scalar.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0286a730(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0286a784(void* p) { return true; }

extern "C" unsigned char data_10149930[];

extern "C" unsigned char data_10149954[];

extern "C" unsigned char data_10149940[];

extern "C" unsigned char data_10149968[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030e9c7c(void*, void*, void*);

struct RemainsWaterNormal {
    unsigned char unknown_0[32];
    void* params[4];
};

extern "C" void fn_0286add8(RemainsWaterNormal* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_10149930;
    if (true) {
        fn_030e9c7c(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10149954;
    }
    if (true) {
        fn_030e9c7c(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10149940;
    }
    if (true) {
        fn_030e9c7c(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10149968;
    }
    fn_030e9c7c(self, &self->params[3], &key);
}

extern "C" bool fn_0286af5c(void* owner, const unsigned char* input, const void* key) {
    return lookup_copy::store_scalar<4>(owner, input, key);
}

extern "C" bool fn_0286b0bc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0286b0c8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0286b0d4(void* p) { return false; }

extern "C" bool fn_0286b0dc(void* p) { return false; }

extern "C" bool fn_0286b0e4(void* p) { return true; }

extern "C" bool fn_0286b0ec(void* p) { return false; }

extern "C" bool fn_0286b0f4(void* p) { return false; }

extern "C" bool fn_0286b0fc(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0286b260(const void* object) {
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

extern "C" void* fn_0286b268(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0286b288(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0286b290(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d780, data_1048d784, data_101498c4, Token,
                            data_10485ed8, data_10486e88, data_101498b4, Token, data_10485ed0,
                            data_10486d38, data_101498a4);

extern "C" bool fn_0286b29c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
