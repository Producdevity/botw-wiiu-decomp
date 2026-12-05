#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100e87c4[];

extern "C" void* fn_025986f4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100e87c4;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02598758(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_025987ac(void* p) { return true; }

typedef float f32;

extern "C" void fn_0317be7c(void*);

extern "C" void fn_0317f94c(void*, float);

extern "C" f32 data_100e87b0;

namespace {
struct Owner {
    unsigned char padding_0[0x38C];
    void* effect;
};
} // namespace

extern "C" void fn_02598958(void** object) {
    void* effect;

    effect = (static_cast<Owner*>(*object))->effect;
    if (effect != 0) {
        fn_0317f94c(effect, data_100e87b0);
        fn_0317be7c(effect);
    }
}

extern "C" void fn_025989a4(void* self) {}

extern "C" bool fn_02598a0c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02598a18(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02598a24(void*) { return false; }

extern "C" bool fn_02598a2c(void*) { return false; }

extern "C" bool fn_02598a34(void* p) { return true; }

extern "C" bool fn_02598a3c(void* p) { return false; }

extern "C" bool fn_02598a44(void* p) { return false; }

extern "C" bool fn_02598a4c(void*) { return true; }

extern "C" void fn_02598a54(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02598a64(const void* object) {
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

extern "C" void* fn_02598a6c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02598a8c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02598a94(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b460, data_1048b464, data_100e879c, Token,
                            data_10485ed8, data_10486e88, data_100e878c, Token, data_10485ed0,
                            data_10486d38, data_100e877c);

extern "C" bool fn_02598aa0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
