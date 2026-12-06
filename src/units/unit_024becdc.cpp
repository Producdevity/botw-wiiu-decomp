#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_024bdee4(void* p) { return (char*)p + 132; }

extern "C" bool fn_02b1b0a0(void* object);

extern "C" bool fn_024be03c(void* self) {
    if (**(char**)((char*)self + 40) != 0) {
        if (!fn_02b1b0a0((char*)self + 56))
            return false;
    }
    return true;
}

extern "C" unsigned char data_100c6ca8[];

extern "C" unsigned char data_100c6c90[];

extern "C" unsigned char data_100c6c80[];

extern "C" unsigned char data_100c6cb8[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

struct AddCarriedBase {
    unsigned char unknown_0[32];
    void* params[4];
};

extern "C" void fn_024beb4c(AddCarriedBase* self) {
    SafeString key;
    const SafeString* k = &key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_100c6ca8;
    if (true) {
        fn_030e9be0(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100c6c90;
    }
    if (true) {
        fn_030e9d18(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100c6c80;
    }
    if (true) {
        fn_030e9d18(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100c6cb8;
    }
    fn_030e9aa8(self, &self->params[3], k);
}

extern "C" bool fn_024bef04(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024bef10(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024bef1c(void* p) { return false; }

extern "C" bool fn_024bef24(void* p) { return true; }

extern "C" bool fn_024bef2c(void* p) { return false; }

extern "C" bool fn_024bef34(void* p) { return false; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_024bef4c(const void* object) {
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

extern "C" void* fn_024bef54(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024bef74(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024bef7c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b154, data_1048b158, data_100c6c10, Token,
                            data_10485ed8, data_10486e88, data_100c6c00, Token, data_10485ed0,
                            data_10486d38, data_100c6bf0);

extern "C" bool fn_024bef88(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
