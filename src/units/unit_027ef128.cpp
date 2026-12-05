#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_027fac3c(void*, const void*);

extern "C" unsigned char data_10138880[];

extern "C" const float data_101387f8;

extern "C" void* fn_027eeb94(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(364);
        if (!storage)
            return storage;
    }
    fn_027fac3c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10138880;
    {
        char* m1 = (char*)storage + 332;
        if (!m1)
            m1 = (char*)fn_0308e578(12);
        if (m1) {
            *(unsigned*)(m1) = 0;
            *(unsigned*)(m1 + 4) = 0;
            *(unsigned*)(m1 + 8) = 0;
        }
    }
    {
        char* m2 = (char*)storage + 344;
        if (!m2)
            m2 = (char*)fn_0308e578(12);
        if (m2) {
            *(float*)(m2) = data_101387f8;
            *(float*)(m2 + 4) = data_101387f8;
            *(float*)(m2 + 8) = data_101387f8;
        }
    }
    *(unsigned char*)((char*)storage + 356) = 0;
    *(unsigned*)((char*)storage + 360) = 0;
    return storage;
}

extern "C" void fn_027fb01c(void* object, unsigned flags);

extern "C" void fn_027eec54(void* object, unsigned flags) {
    teardown::destroy<fn_027fb01c, 0, 0>(object, flags);
}

extern "C" unsigned char data_10138858[];

extern "C" unsigned char data_10138844[];

extern "C" unsigned char data_10138834[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_027fc594(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_030e9c7c(void*, void*, void*);

extern "C" void fn_027eef90(void* self) {
    SafeString key;
    if (true) {
        if (true) {
            fn_027fc594(self);
            key.vtable = &data_10263910;
            key.string = (const char*)data_10138858;
            fn_030e9b44(self, (char*)self + 332, &key);
            key.vtable = &data_10263910;
            key.string = (const char*)data_10138844;
        }
        fn_030e9be0(self, (char*)self + 336, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10138858;
        key.string = (const char*)data_10138834;
    }
    fn_030e9c7c(self, (char*)self + 340, &key);
}

extern "C" unsigned data_104e66b8;

extern "C" float data_104e66bc;

extern "C" float data_104e66c0;

extern "C" unsigned data_104e66c4;

extern "C" const float data_10138878;

extern "C" const float data_1013887c;

extern "C" void fn_027ef128() {
    data_104e66b8 = 0;
    data_104e66bc = data_10138878;
    data_104e66c0 = data_1013887c;
    data_104e66c4 = 0x8004efu;
}

extern "C" bool fn_027ef168(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027ef174(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027ef180(void* p) { return false; }

extern "C" bool fn_027ef188(void* p) { return false; }

extern "C" bool fn_027ef190(void* p) { return true; }

extern "C" bool fn_027ef198(void* p) { return false; }

extern "C" bool fn_027ef1a0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_027ef1b8(const void* object) {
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

extern "C" void* fn_027ef1c0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027ef1e0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027ef1e8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d0b8, data_1048d0bc, data_101387d8, Pointer,
                            data_1048bb18, data_1048bb1c, data_101387c8, Pointer, data_10485ed8,
                            data_10486e88, data_101387b8, Pointer, data_10485ed0, data_10486d38,
                            data_101387a8);

extern "C" bool fn_027ef1f8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
