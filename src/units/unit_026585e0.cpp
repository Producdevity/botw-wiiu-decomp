#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_101017c0[];

extern "C" void* fn_02658280(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_101017c0;
    *(unsigned char*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026582ec(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02658340(void*, void*) { return true; }

extern "C" void fn_0265853c(void*) {}

typedef int s32;

typedef unsigned int u32;

namespace {
struct Target {
    char padding_0[0x20];
    signed char value_20;
};

typedef u32* (*IdGetter)(void**);
} // namespace

extern "C" s32 fn_02658544(void* object, void** source) {
    void* const* first_vtable;
    void* const* second_vtable;
    if (*reinterpret_cast<IdGetter>((first_vtable = static_cast<void* const*>(*source))[9])(
            source) == 0x03000015U) {
        reinterpret_cast<Target*>(object)->value_20 = 0;
    } else if (*reinterpret_cast<IdGetter>((second_vtable = static_cast<void* const*>(*source))[9])(
                   source) == 0x03000016U) {
        reinterpret_cast<Target*>(object)->value_20 = 1;
    }
    return 0;
}

extern "C" unsigned data_104d9be4;

extern "C" float data_104d9be8;

extern "C" float data_104d9bec;

extern "C" unsigned data_104d9bf0;

extern "C" const float data_101017b8;

extern "C" const float data_101017bc;

extern "C" void fn_026585e0() {
    data_104d9be4 = 0;
    data_104d9be8 = data_101017b8;
    data_104d9bec = data_101017bc;
    data_104d9bf0 = 0x8004efu;
}

extern "C" bool fn_02658620(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0265862c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02658638(void*) { return false; }

extern "C" bool fn_02658640(void*) { return false; }

extern "C" bool fn_02658648(void* p) { return true; }

extern "C" bool fn_02658650(void* p) { return false; }

extern "C" bool fn_02658658(void*) { return true; }

extern "C" void fn_02658660(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02658670(const void* object) {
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

extern "C" void* fn_02658678(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02658698(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026586a0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c228, data_1048c22c, data_1010178c, Token,
                            data_10485ed8, data_10486e88, data_1010177c, Token, data_10485ed0,
                            data_10486d38, data_1010176c);

extern "C" bool fn_026586ac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
