#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_100deefc;

extern "C" void* fn_037b7cf0(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0255b894(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(68);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = &data_100deefc;
    void* member = (char*)storage + 32;
    if (!member) {
        member = fn_0308e578(36);
        if (!member)
            return storage;
    }
    {
        *(unsigned*)((char*)member + 0) = 0;
        *(unsigned*)((char*)member + 4) = 0;
        *(unsigned*)((char*)member + 8) = 0;
        *(unsigned*)((char*)member + 12) = 0;
        *(unsigned*)((char*)member + 16) = 0;
        *(unsigned*)((char*)member + 20) = 0;
        *(unsigned*)((char*)member + 24) = 0;
        *(unsigned*)((char*)member + 28) = 0;
        *(unsigned*)((char*)member + 32) = 0;
    }
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0255b938(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0255b98c(void* p) { return true; }

namespace {
struct Object {
    void* source;
    char unknown_4[0x1C];
    void** slot_20;
    char unknown_24[8];
    float* base_2c;
};
} // namespace

extern "C" float fn_02b6bce4(void*, void*);

extern "C" float fn_0255bafc(void* self) {
    Object* object = (Object*)self;
    float* base = object->base_2c;
    void*** slot = &object->slot_20;
    float offset = fn_02b6bce4(object->source, **slot);
    return *base + offset;
}

extern "C" bool fn_0255c7ec(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0255c830(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0255c9a4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0255c9b0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0255c9bc(void* p) { return false; }

extern "C" bool fn_0255c9c4(void* p) { return false; }

extern "C" bool fn_0255c9cc(void* p) { return true; }

extern "C" bool fn_0255c9d4(void* p) { return false; }

extern "C" bool fn_0255c9dc(void* p) { return false; }

extern "C" bool fn_0255c9e4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0255ccd8(const void* object) {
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

extern "C" void* fn_0255cce0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0255cd00(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0255cd08(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b934, data_1048b930, data_100dee00, Token,
                            data_10485ed8, data_10486e88, data_100dedf0, Token, data_10485ed0,
                            data_10486d38, data_100dede0);

extern "C" bool fn_0255cd14(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
