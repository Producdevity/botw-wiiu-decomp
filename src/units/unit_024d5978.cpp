#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100ca2c4[];

extern "C" const float data_100ca200;

extern "C" void* fn_024d4cfc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(72);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100ca2c4;
    {
        char* m1 = (char*)storage + 32;
        if (!m1)
            m1 = (char*)fn_0308e578(20);
        if (m1) {
            *(unsigned*)(m1) = 0;
            *(unsigned*)(m1 + 4) = 0;
            *(unsigned*)(m1 + 8) = 0;
            *(unsigned*)(m1 + 12) = 0;
            *(unsigned*)(m1 + 16) = 0;
        }
    }
    {
        char* m2 = (char*)storage + 52;
        if (!m2)
            m2 = (char*)fn_0308e578(12);
        if (m2) {
            *(float*)(m2) = data_100ca200;
            *(float*)(m2 + 4) = data_100ca200;
            *(float*)(m2 + 8) = data_100ca200;
        }
    }
    *(unsigned char*)((char*)storage + 64) = 1;
    *(unsigned*)((char*)storage + 68) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_024d4dc8(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_024d4e1c(void* p) { return true; }

extern "C" bool fn_024d5ba0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_024d5cf0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024d5cfc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024d5d08(void* p) { return false; }

extern "C" bool fn_024d5d10(void* p) { return false; }

extern "C" bool fn_024d5d18(void* p) { return true; }

extern "C" bool fn_024d5d20(void* p) { return false; }

extern "C" bool fn_024d5d28(void* p) { return false; }

extern "C" bool fn_024d5d30(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_024d5ed8(const void* object) {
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

extern "C" void* fn_024d5ee0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024d5f00(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024d5f08(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b2cc, data_1048b2d0, data_100ca1a0, Token,
                            data_10485ed8, data_10486e88, data_100ca190, Token, data_10485ed0,
                            data_10486d38, data_100ca180);

extern "C" bool fn_024d5f14(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
