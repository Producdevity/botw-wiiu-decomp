#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_028a1e48(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10153394[];

extern "C" void* fn_028a1e9c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10153394;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    *(unsigned*)((char*)storage + 40) = 0;
    *(unsigned*)((char*)storage + 44) = 0;
    return storage;
}

extern "C" void fn_028a1f14(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

typedef signed char s8;

typedef int s32;

extern "C" void* fn_037a7f44(void*, void*, const char*);

extern "C" s8 data_10153324;

extern "C" s32 data_1015332c;

namespace {
struct Owner {
    unsigned char padding_0[0xF4];
    s32 value;
};

struct Object {
    Owner* owner;
    unsigned char padding_4[0x24];
    s32 value;
    void* handle;
};
} // namespace

extern "C" s32 fn_028a1f68(void* object) {
    Object* self = (Object*)object;
    Owner* owner = self->owner;

    self->value = owner->value;
    self->handle = fn_037a7f44(owner, &data_1015332c, (const char*)&data_10153324);
    return 1;
}

extern "C" unsigned char data_10153364[];

extern "C" unsigned char data_10153370[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_028a24a0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10153364;
        fn_030e9be0(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10153370;
    }
    fn_030e9d18(self, (char*)self + 36, &key);
}

extern "C" void fn_028a2514(void*);

extern "C" void fn_028a2574(void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" s32 data_10153380;

extern "C" void fn_028a25d4(void* object) {
    fn_028a2514(object);
    fn_028a2574(object);
    fn_037b8284(object, &data_10153380, 0);
}

extern "C" unsigned data_104eca0c;

extern "C" float data_104eca10;

extern "C" float data_104eca14;

extern "C" unsigned data_104eca18;

extern "C" const float data_1015338c;

extern "C" const float data_10153390;

extern "C" void fn_028a2620() {
    data_104eca0c = 0;
    data_104eca10 = data_1015338c;
    data_104eca14 = data_10153390;
    data_104eca18 = 0x8004efu;
}

extern "C" bool fn_028a2660(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_028a27d4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028a27e0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028a27ec(void* p) { return false; }

extern "C" bool fn_028a27f4(void* p) { return false; }

extern "C" bool fn_028a27fc(void* p) { return true; }

extern "C" bool fn_028a2804(void* p) { return false; }

extern "C" bool fn_028a280c(void* p) { return false; }

extern "C" bool fn_028a2814(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_028a2978(const void* object) {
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

extern "C" void* fn_028a2980(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028a29a0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028a29a8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b590, data_1048b594, data_10153314, Token,
                            data_10485ed8, data_10486e88, data_10153304, Token, data_10485ed0,
                            data_10486d38, data_101532f4);

extern "C" bool fn_028a29b4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
