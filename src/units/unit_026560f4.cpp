#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_101010b4[];

extern "C" const float data_10100fb4;

extern "C" void* fn_026546dc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(80);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_101010b4;
    {
        char* m1 = (char*)storage + 32;
        if (!m1)
            m1 = (char*)fn_0308e578(32);
        if (m1) {
            *(unsigned*)(m1) = 0;
            *(unsigned*)(m1 + 4) = 0;
            *(unsigned*)(m1 + 8) = 0;
            *(unsigned*)(m1 + 12) = 0;
            *(unsigned*)(m1 + 16) = 0;
            *(unsigned*)(m1 + 20) = 0;
            *(unsigned*)(m1 + 24) = 0;
            *(unsigned*)(m1 + 28) = 0;
        }
    }
    *(unsigned*)((char*)storage + 64) = 0;
    {
        char* m2 = (char*)storage + 68;
        if (!m2)
            m2 = (char*)fn_0308e578(12);
        if (m2) {
            *(float*)(m2) = data_10100fb4;
            *(float*)(m2 + 4) = data_10100fb4;
            *(float*)(m2 + 8) = data_10100fb4;
        }
    }
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026547ac(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02654c28(char* self) { return *(int*)(*(char**)(self + 64) + 4) == -1; }

extern "C" bool fn_02654e14(void* p) { return *(unsigned*)(*(char**)((char*)p + 64) + 4) == 1u; }

extern "C" bool fn_02655324(void* p) { return *(unsigned*)(*(char**)((char*)p + 64) + 4) == 2u; }

extern "C" bool fn_0265533c(void* object) {
    return (*(int*)(*(char**)((char*)object + 64) + 4)) == 0;
}

typedef signed char s8;

typedef int s32;

extern "C" int fn_02654be8(void*);

extern "C" bool fn_02654c28(char*);

extern "C" void fn_02654c40(void*);

extern "C" bool fn_02654e14(void*);

extern "C" void fn_02654e2c(void*, void*);

extern "C" void fn_02654fbc(void*);

extern "C" bool fn_02655324(void*);

namespace {
struct Object {
    char unknown_0[0x3C];
    void* target;
};

inline Object* fields(s8* object) { return reinterpret_cast<Object*>(object); }
} // namespace

extern "C" s32 fn_02655508(s8* object) {
    if (fn_02654be8(object) != 0) {
        fn_02654c40(object);
        return 1;
    }
    if (fn_02654e14(object) != 0) {
        fn_02654e2c(object, fields(object)->target);
        return 1;
    }
    if (fn_02655324(object) == 0 && fn_02654c28(reinterpret_cast<char*>(object)) != 0) {
        fn_02654fbc(object);
    }
    return 0;
}

extern "C" bool fn_0265623c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02656280(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_026563f4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02656400(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0265640c(void* p) { return false; }

extern "C" bool fn_02656414(void* p) { return false; }

extern "C" bool fn_0265641c(void* p) { return true; }

extern "C" bool fn_02656424(void* p) { return false; }

extern "C" bool fn_0265642c(void* p) { return false; }

extern "C" bool fn_02656434(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02656728(const void* object) {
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

extern "C" void* fn_02656730(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02656750(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02656758(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c204, data_1048c200, data_10100f8c, Token,
                            data_10485ed8, data_10486e88, data_10100f7c, Token, data_10485ed0,
                            data_10486d38, data_10100f6c);

extern "C" bool fn_02656764(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
