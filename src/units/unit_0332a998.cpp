#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_scalar.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0332926c(void* p) { return (char*)p + 20; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_03329274(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_102b16b8[];

extern "C" const float data_102b14fc;

extern "C" void* fn_033292c8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(84);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_102b16b8;
    {
        char* m1 = (char*)storage + 32;
        if (!m1)
            m1 = (char*)fn_0308e578(36);
        if (m1) {
            *(unsigned*)(m1) = 0;
            *(unsigned*)(m1 + 4) = 0;
            *(unsigned*)(m1 + 8) = 0;
            *(unsigned*)(m1 + 12) = 0;
            *(unsigned*)(m1 + 16) = 0;
            *(unsigned*)(m1 + 20) = 0;
            *(unsigned*)(m1 + 24) = 0;
            *(unsigned*)(m1 + 28) = 0;
            *(unsigned*)(m1 + 32) = 0;
        }
    }
    {
        char* m2 = (char*)storage + 68;
        if (!m2)
            m2 = (char*)fn_0308e578(12);
        if (m2) {
            *(float*)(m2) = data_102b14fc;
            *(float*)(m2 + 4) = data_102b14fc;
            *(float*)(m2 + 8) = data_102b14fc;
        }
    }
    *(unsigned*)((char*)storage + 80) = 0;
    return storage;
}

extern "C" unsigned data_1054dfb8;

extern "C" float data_1054dfbc;

extern "C" float data_1054dfc0;

extern "C" unsigned data_1054dfc4;

extern "C" const float data_102b16b0;

extern "C" const float data_102b16b4;

extern "C" void fn_0332a998() {
    data_1054dfb8 = 0;
    data_1054dfbc = data_102b16b0;
    data_1054dfc0 = data_102b16b4;
    data_1054dfc4 = 0x8004efu;
}

extern "C" bool fn_0332a9d8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0332aa1c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_0332aa60(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0332aaa4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0332aae8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_0332ab2c(void* owner, const unsigned* input, const void* key) {
    return lookup_copy::store_scalar<1>(owner, input, key);
}

extern "C" bool fn_0332ab80(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0332abe8(void* owner, const unsigned char* input, const void* key) {
    return lookup_copy::store_scalar<4>(owner, input, key);
}

extern "C" bool fn_0332ad48(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0332ad54(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0332ad60(void* p) { return false; }

extern "C" bool fn_0332ad68(void* p) { return false; }

extern "C" bool fn_0332ad70(void* p) { return true; }

extern "C" bool fn_0332ad78(void* p) { return true; }

extern "C" bool fn_0332ad80(void* p) { return false; }

extern "C" bool fn_0332ad88(void* p) { return false; }

extern "C" bool fn_0332ad90(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0332baa8(const void* object) {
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

extern "C" void* fn_0332bab0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0332bad0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0332bad8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104901d8, data_10492e44, data_102b14dc, Token,
                            data_10485ed8, data_10486e88, data_102b14cc, Token, data_10485ed0,
                            data_10486d38, data_102b14bc);

extern "C" bool fn_0332bae4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
