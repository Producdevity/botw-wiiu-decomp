#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1015be24[];

extern "C" const float data_1015bd80;

extern "C" void* fn_028e7ec0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(60);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_1015be24;
    {
        char* m1 = (char*)storage + 32;
        if (!m1)
            m1 = (char*)fn_0308e578(12);
        if (m1) {
            *(unsigned*)(m1) = 0;
            *(unsigned*)(m1 + 4) = 0;
            *(unsigned*)(m1 + 8) = 0;
        }
    }
    *(unsigned char*)((char*)storage + 44) = 0;
    *(unsigned char*)((char*)storage + 45) = 0;
    *(unsigned char*)((char*)storage + 46) = 0;
    {
        char* m2 = (char*)storage + 48;
        if (!m2)
            m2 = (char*)fn_0308e578(12);
        if (m2) {
            *(float*)(m2) = data_1015bd80;
            *(float*)(m2 + 4) = data_1015bd80;
            *(float*)(m2 + 8) = data_1015bd80;
        }
    }
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_028e7f84(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" int fn_028e7fd8() { return 1; }

extern "C" unsigned char data_1015bdf8[];

extern "C" unsigned char data_1015bdd0[];

extern "C" unsigned char data_1015bde4[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" void fn_028e85b4(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1015bdd0;
            key.string = (const char*)data_1015bdf8;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9d18(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1015bde4;
    }
    last_ref = key_ref;
    fn_030e9d18(self, (char*)self + 40, last_ref);
}

extern "C" bool fn_028e8c60(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028e8c6c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028e8c78(void* p) { return false; }

extern "C" bool fn_028e8c80(void* p) { return false; }

extern "C" bool fn_028e8c88(void* p) { return true; }

extern "C" bool fn_028e8c90(void* p) { return false; }

extern "C" bool fn_028e8c98(void* p) { return false; }

extern "C" bool fn_028e8ca0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_028e8cb8(const void* object) {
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

extern "C" void* fn_028e8cc0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028e8ce0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028e8ce8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c218, data_1048c21c, data_1015bd40, Token,
                            data_10485ed8, data_10486e88, data_1015bd30, Token, data_10485ed0,
                            data_10486d38, data_1015bd20);

extern "C" bool fn_028e8cf4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
