#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025918dc(void*, const void*);

extern "C" unsigned char data_101541d0[];

extern "C" void* fn_028a67e0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(196);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_025918dc(storage, a);
    *(const void**)((char*)storage + 12) = data_101541d0;
    *(unsigned*)((char*)storage + 188) = 0;
    *(unsigned*)((char*)storage + 192) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_028a6850(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" void fn_02592a30(void*, void*);

extern "C" void fn_028a68a8(void* self, void* params) { fn_02592a30(self, params); }

extern "C" unsigned char data_10154194[];

extern "C" unsigned char data_101541a4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02594ef8(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_028a68b4(void* self) {
    SafeString key;
    if (true) {
        fn_02594ef8(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10154194;
        fn_030e9be0(self, (char*)self + 188, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101541a4;
    }
    fn_030e9be0(self, (char*)self + 192, &key);
}

extern "C" float fn_02b6bce4(void*, void*);

namespace {
struct OwnerKeyScaleSource {
    void* owner;
    char unknown_4[0x20];
    void** key;
    char unknown_28[0x94];
    float* base;
    float* scale;
};
} // namespace

extern "C" float fn_028a6930(void* object) {
    void*** keyRef = &static_cast<OwnerKeyScaleSource*>(object)->key;
    float** scaleRef = &static_cast<OwnerKeyScaleSource*>(object)->scale;
    float* base = static_cast<OwnerKeyScaleSource*>(object)->base;
    return fn_02b6bce4(static_cast<OwnerKeyScaleSource*>(object)->owner, **keyRef) * **scaleRef +
           *base;
}

extern "C" bool fn_028a6eac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028a6eb8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028a6ec4(void*) { return false; }

extern "C" bool fn_028a6ecc(void*) { return false; }

extern "C" bool fn_028a6ed4(void* p) { return true; }

extern "C" bool fn_028a6edc(void* p) { return false; }

extern "C" bool fn_028a6ee4(void* p) { return false; }

extern "C" bool fn_028a6eec(void*) { return true; }

extern "C" void fn_028a6ef4(void*) {}

extern "C" int fn_028a6f04(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_028a6f0c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_028a6f2c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028a6f34(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_028a6f7c(void* p) { return true; }

extern "C" bool fn_028a6f84(void* p) { return false; }

extern "C" bool fn_028a6f8c(void* p) { return false; }

extern "C" bool fn_028a6f94(void* p) { return false; }

extern "C" bool fn_028a6f9c(void* p) { return false; }

extern "C" bool fn_028a6fa4(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c64c, data_1048c650, data_10154154, Pointer,
                            data_1048b5e0, data_1048b5e4, data_10154134, Pointer, data_10485ed8,
                            data_10486e88, data_10154124, Pointer, data_10485ed0, data_10486d38,
                            data_10154114);

extern "C" bool fn_028a6fac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
