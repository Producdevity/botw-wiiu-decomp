#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" void fn_02b27110(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void*, unsigned);

extern "C" void fn_02863894(void* object, s32 flags) {
    if (object != 0) {
        fn_02b27110((char*)object + 0x74, 2U);
        fn_037b7d90(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_028638f4(void* p) { return true; }

extern "C" void fn_02b273a4(void*, void*);

extern "C" void fn_02863b84(void* object) { fn_02b273a4((char*)object + 116, *(void**)object); }

extern "C" unsigned char data_10149024[];

extern "C" unsigned char data_10149038[];

extern "C" unsigned char data_1014904c[];

extern "C" unsigned char data_10149060[];

extern "C" unsigned char data_10149070[];

extern "C" unsigned char data_10149084[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_030ea284(void*, void*, void*);

struct RemainsWaterBattleRoot {
    unsigned char unknown_0[32];
    void* params[6];
};

extern "C" void fn_02864688(RemainsWaterBattleRoot* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_10149024;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10149038;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1014904c;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10149060;
    }
    if (true) {
        fn_030e9be0(self, &self->params[3], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10149070;
    }
    if (true) {
        fn_030e9be0(self, &self->params[4], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10149084;
    }
    fn_030ea284(self, &self->params[5], &key);
}

extern "C" bool fn_02864ba4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02864bb0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02864bbc(void* p) { return false; }

extern "C" bool fn_02864bc4(void* p) { return false; }

extern "C" bool fn_02864bcc(void* p) { return true; }

extern "C" bool fn_02864bd4(void* p) { return false; }

extern "C" bool fn_02864bdc(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02864bf4(const void* object) {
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

extern "C" void* fn_02864bfc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02864c1c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02864c24(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d76c, data_1048d768, data_10148f1c, Token,
                            data_10485ed8, data_10486e88, data_10148f0c, Token, data_10485ed0,
                            data_10486d38, data_10148efc);

extern "C" bool fn_02864c30(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
