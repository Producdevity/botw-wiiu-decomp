#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0293df3c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

namespace {
struct Object {
    char unknown_0[0x38];
    unsigned char* source;
    char unknown_3c[0x5];
    char flag;
};
} // namespace

extern "C" int fn_0293df90(void* object) {
    Object* self = (Object*)object;
    if (*self->source != 0) {
        self->flag = 0;
    }
    return 1;
}

extern "C" unsigned char data_1016baac[];

extern "C" unsigned char data_1016bacc[];

extern "C" unsigned char data_1016babc[];

extern "C" unsigned char data_1016badc[];

extern "C" unsigned char data_1016baec[];

extern "C" unsigned char data_1016baf8[];

extern "C" unsigned char data_1016bb14[];

extern "C" unsigned char data_1016bb04[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_030ea0cc(void*, void*, void*);

struct TreasureBoxRoot {
    unsigned char unknown_0[32];
    void* params[8];
};

extern "C" void fn_0293ec9c(TreasureBoxRoot* self) {
    SafeString key;
    SafeString* k = &key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_1016baac;
    if (true) {
        fn_030e9be0(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1016bacc;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1016babc;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1016badc;
    }
    if (true) {
        fn_030e9be0(self, &self->params[3], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1016baec;
    }
    if (true) {
        fn_030e9be0(self, &self->params[4], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1016baf8;
    }
    if (true) {
        fn_030e9d18(self, &self->params[5], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1016bb14;
    }
    if (true) {
        fn_030ea0cc(self, &self->params[6], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1016bb04;
    }
    fn_030ea0cc(self, &self->params[7], k);
}

extern "C" bool fn_0293eef0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0293eefc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0293ef08(void* p) { return false; }

extern "C" bool fn_0293ef10(void* p) { return false; }

extern "C" bool fn_0293ef18(void* p) { return true; }

extern "C" bool fn_0293ef20(void* p) { return false; }

extern "C" bool fn_0293ef28(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0293ef40(const void* object) {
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

extern "C" void* fn_0293ef48(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0293ef68(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0293ef70(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e0b8, data_1048e0bc, data_1016ba40, Token,
                            data_10485ed8, data_10486e88, data_1016ba30, Token, data_10485ed0,
                            data_10486d38, data_1016ba20);

extern "C" bool fn_0293ef7c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
