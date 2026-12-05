#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" void fn_02b614e0(void*);

extern "C" unsigned char data_100d4cd4[];

extern "C" const float data_100d4c04;

extern "C" void* fn_02513eac(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(76);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100d4cd4;
    {
        char* m1 = (char*)storage + 32;
        if (!m1)
            m1 = (char*)fn_0308e578(16);
        if (m1) {
            *(unsigned*)(m1) = 0;
            *(unsigned*)(m1 + 4) = 0;
            *(unsigned*)(m1 + 8) = 0;
            *(unsigned*)(m1 + 12) = 0;
        }
    }
    *(unsigned*)((char*)storage + 48) = 0;
    fn_02b614e0((char*)storage + 52);
    {
        char* m2 = (char*)storage + 60;
        if (!m2)
            m2 = (char*)fn_0308e578(12);
        if (m2) {
            *(float*)(m2) = data_100d4c04;
            *(float*)(m2 + 4) = data_100d4c04;
            *(float*)(m2 + 8) = data_100d4c04;
        }
    }
    *(unsigned char*)((char*)storage + 72) = 0;
    return storage;
}

typedef int s32;

extern "C" void fn_02b61568(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void*, unsigned);

extern "C" void fn_02513f78(void* object, s32 flags) {
    if (object != 0) {
        fn_02b61568((char*)object + 0x34, 2U);
        fn_037b7d90(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_02514b00(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02514c50(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02514c5c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02514c68(void* p) { return false; }

extern "C" bool fn_02514c70(void* p) { return false; }

extern "C" bool fn_02514c78(void* p) { return true; }

extern "C" bool fn_02514c80(void* p) { return false; }

extern "C" bool fn_02514c88(void* p) { return false; }

extern "C" bool fn_02514c90(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02514e38(const void* object) {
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

extern "C" void* fn_02514e40(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02514e60(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02514e68(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b648, data_1048b644, data_100d4bf4, Token,
                            data_10485ed8, data_10486e88, data_100d4be4, Token, data_10485ed0,
                            data_10486d38, data_100d4bd4);

extern "C" bool fn_02514e74(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
