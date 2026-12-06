#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_10161af4;

extern "C" float data_10161a78;

extern "C" void* fn_037b7cf0(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0290c6a8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(68);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = &data_10161af4;
    void* member = (char*)storage + 32;
    if (!member)
        member = fn_0308e578(16);
    if (member) {
        *(unsigned*)((char*)member + 0) = 0;
        *(unsigned*)((char*)member + 4) = 0;
        *(unsigned*)((char*)member + 8) = 0;
        *(unsigned*)((char*)member + 12) = 0;
    }
    *(float*)((char*)storage + 48) = data_10161a78;
    *(unsigned*)((char*)storage + 52) = 1;
    if (!((char*)storage + 56))
        fn_0308e578(12);
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0290c75c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0290c7b0(void* p) { return true; }

typedef int s32;

typedef float f32;

extern "C" float fn_0290c7b8(void*);

extern "C" int fn_0290c890(void*);

extern "C" void fn_0290ca04(void*);

extern "C" void fn_0290cb30(void*);

namespace {
struct Object {
    char unknown_0[0x30];
    f32 value_30;
    s32 value_34;
};
} // namespace

extern "C" void fn_0290cbd8(void* object) {
    ((Object*)object)->value_30 = fn_0290c7b8(object);
    ((Object*)object)->value_34 = fn_0290c890(object);
    fn_0290ca04(object);
    fn_0290cb30(object);
}

extern "C" unsigned char data_10161ac4[];

extern "C" unsigned char data_10161ab4[];

extern "C" unsigned char data_10161abc[];

extern "C" unsigned char data_10161ad0[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct SwarmRangeKeepCircleMove {
    unsigned char unknown_0[32];
    void* params[4];
};

extern "C" void fn_0290cfd8(SwarmRangeKeepCircleMove* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_10161ac4;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10161ab4;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10161abc;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10161ad0;
    }
    fn_030e9be0(self, &self->params[3], &key);
}

extern "C" int fn_0290d08c(void* object) { return (*(unsigned char*)((char*)object + 11)) & 1; }

extern "C" bool fn_0290d224(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0290d398(void* p) { return false; }

extern "C" bool fn_0290d3a0(void* p) { return false; }

extern "C" bool fn_0290d3a8(void* p) { return true; }

extern "C" bool fn_0290d3b0(void* p) { return false; }

extern "C" bool fn_0290d3b8(void* p) { return false; }

extern "C" bool fn_0290d3c0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0290d524(const void* object) {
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

extern "C" void* fn_0290d52c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0290d54c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0290d554(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dd48, data_1048dd44, data_10161a68, Token,
                            data_10485ed8, data_10486e88, data_10161a58, Token, data_10485ed0,
                            data_10486d38, data_10161a48);

extern "C" bool fn_0290d560(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
