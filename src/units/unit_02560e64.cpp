#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_025608c4(void* p) { return false; }

extern "C" bool fn_025609d8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025609e4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025609f0(void* p) { return false; }

extern "C" bool fn_025609f8(void* p) { return false; }

extern "C" bool fn_02560a00(void* p) { return true; }

extern "C" bool fn_02560a08(void* p) { return false; }

extern "C" bool fn_02560a10(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02560a28(const void* object) {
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

extern "C" void* fn_02560a30(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02560a50(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02560a58(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100dfd04[];

extern "C" void* fn_02560a68(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100dfd04;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02560ad4(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02560b28(void*, void*) { return true; }

typedef unsigned char u8;

typedef int s32;

typedef unsigned int u32;

typedef float f32;

extern "C" int fn_02b62774(void*);

extern "C" void* data_10463748;

extern "C" f32 data_100dfcec;

namespace {
struct Manager {
    char padding_0[0x14];
    s32 side;
    char padding_18[0xA80 - 0x18];
    u32 flags[2];
    char padding_a88[0xA98 - 0xA88];
    f32 value;
};

struct Object {
    char padding_0[0x20];
    u8* state;
};
} // namespace

extern "C" s32 fn_02560bd8(void* object) {
    Manager* manager = (Manager*)data_10463748;

    if ((manager == 0) || (*((Object*)object)->state == 0) || (fn_02b62774(object) != 0) ||
        ((manager->flags[manager->side ^ 1] >> 2U) & 1) || !(manager->value > data_100dfcec)) {
        return 1;
    }
    return 0;
}

extern "C" void fn_02560d3c(void*) {}

extern "C" unsigned char data_100dfcf0[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_02560d40(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100dfcf0;
    }
    fn_030e9d18(self, (char*)self + 32, &key);
}

extern "C" bool fn_02560eb8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02560ec4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02560ed0(void*) { return false; }

extern "C" bool fn_02560ed8(void*) { return false; }

extern "C" bool fn_02560ee0(void* p) { return true; }

extern "C" bool fn_02560ee8(void* p) { return false; }

extern "C" bool fn_02560ef0(void*) { return true; }

extern "C" void fn_02560ef8(void*) {}

extern "C" int fn_02560f08(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

extern "C" void* fn_02560f10(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02560f30(void*, const void*) { return false; }

extern "C" void fn_02560f38(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b9a8, data_1048b9ac, data_100dfcd0, Token,
                            data_10485ed8, data_10486e88, data_100dfcc0, Token, data_10485ed0,
                            data_10486d38, data_100dfcb0);

extern "C" bool fn_02560f44(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
