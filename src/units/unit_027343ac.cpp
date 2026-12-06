#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" int fn_03177824(void*, void*);

extern "C" s32 fn_027327b8(s32 object, void* context) {
    s32 firstResult;

    firstResult = fn_03177824((void*)(object + 0x84), context) & 1;
    return firstResult & fn_03177824((void*)(object + 0x10C), context);
}

extern "C" void fn_03177734(void*, void*);

namespace {
struct Owner {
    unsigned char unknown_0[0x388];
    void* registry;
};

struct Holder {
    Owner* owner;
    unsigned char unknown_4[0x80];
    unsigned char first[0x88];
    unsigned char second[1];
};
} // namespace

extern "C" void fn_0273305c(void** object) {
    void* registry = ((Holder*)object)->owner->registry;
    if (registry != 0) {
        fn_03177734(registry, ((Holder*)object)->first);
        fn_03177734(registry, ((Holder*)object)->second);
    }
}

extern "C" int fn_0317780c(void*);

namespace {
struct Object {
    unsigned char unknown_0[0x84];
    unsigned char first[0x88];
    unsigned char second[1];
};
} // namespace

extern "C" s32 fn_02733c98(s32 address) {
    Object* self = (Object*)address;
    s32 first_ok = fn_0317780c(self->first) & 1;
    return first_ok & fn_0317780c(self->second);
}

extern "C" void fn_027342e0(void*, int* out, void*, void*, void*, int* in) {
    if (*in != -1)
        *out = 0;
}

extern "C" bool fn_02734400(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0273440c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02734418(void* p) { return false; }

extern "C" bool fn_02734420(void* p) { return true; }

extern "C" bool fn_02734428(void* p) { return false; }

extern "C" bool fn_02734430(void* p) { return false; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02734448(const void* object) {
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

extern "C" void* fn_02734450(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02734470(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02734478(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ca7c, data_1048ca78, data_101202f0, Token,
                            data_10485ed8, data_10486e88, data_101202a8, Token, data_10485ed0,
                            data_10486d38, data_10120298);

extern "C" bool fn_0273457c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
