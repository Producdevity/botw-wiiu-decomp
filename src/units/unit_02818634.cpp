#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void fn_028153c8(void*, const void*);

extern "C" unsigned char data_1013d818[];

extern "C" void* fn_02817644(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(164);
        if (!storage)
            return storage;
    }
    fn_028153c8(storage, arg);
    *(const void**)((char*)storage + 12) = data_1013d818;
    {
        char* m1 = (char*)storage + 108;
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
        char* m2 = (char*)storage + 144;
        if (!m2)
            m2 = (char*)fn_0308e578(16);
        if (m2) {
            *(unsigned*)(m2) = 0;
            *(unsigned*)(m2 + 4) = 0;
            *(unsigned*)(m2 + 8) = 0;
            *(unsigned*)(m2 + 12) = 0;
        }
    }
    *(unsigned char*)((char*)storage + 160) = 0;
    *(unsigned char*)((char*)storage + 161) = 0;
    return storage;
}

extern "C" void fn_028154e0(void* object, unsigned flags);

extern "C" void fn_02817718(void* object, unsigned flags) {
    teardown::destroy<fn_028154e0, 0, 0>(object, flags);
}

extern "C" int fn_02b62a40();

namespace {
struct VTable {
    char padding_0[0x17C];
    void (*method_17c)(void*, int);
};

struct Object {
    char padding_0[0xC];
    VTable* vtable;
};
} // namespace

extern "C" void fn_02818504(void* object) {
    Object* self = (Object*)object;
    void (*method)(void*, int) = self->vtable->method_17c;
    method(object, fn_02b62a40());
}

extern "C" bool fn_0281885c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_028189d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028189dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028189e8(void* p) { return false; }

extern "C" bool fn_028189f0(void* p) { return false; }

extern "C" bool fn_028189f8(void* p) { return true; }

extern "C" bool fn_02818a00(void* p) { return false; }

extern "C" bool fn_02818a08(void* p) { return false; }

extern "C" bool fn_02818a10(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02818b74(const void* object) {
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

extern "C" void* fn_02818b7c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02818b9c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02818ba4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d338, data_1048d33c, data_1013d670, Pointer,
                            data_1048d334, data_1048d330, data_1013d660, Pointer, data_10485ed8,
                            data_10486e88, data_1013d650, Pointer, data_10485ed0, data_10486d38,
                            data_1013d640);

extern "C" bool fn_02818bd8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" const int data_10263910;

extern "C" const int data_1013d690;

namespace {
struct Storage {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_02818cd4(void*, void* storage) {
    Storage* result = static_cast<Storage*>(storage);
    if (!result) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return;
    }
    result->second = &data_10263910;
    result->first = &data_1013d690;
}
