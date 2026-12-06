#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021aab18(void*, const void*);

extern "C" void fn_02b614e0(void*);

extern "C" unsigned char data_1003e83c[];

extern "C" void* fn_021a72f8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    fn_021aab18(storage, arg);
    *(const void**)((char*)storage + 12) = data_1003e83c;
    fn_02b614e0((char*)storage + 40);
    return storage;
}

extern "C" void fn_02b61568(void* object, unsigned flags);

extern "C" void fn_021aabd8(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_021a7364(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        fn_02b61568(static_cast<unsigned char*>(object) + 40, 2);
        fn_021aabd8(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_021aac34(void*);

extern "C" void fn_02b61634(void*, void*, void*);

extern "C" void* fn_037966a8(void*);

namespace {
struct HolderMemberView {
    char unknown_0[0x28];
    char member[1];
};
} // namespace

extern "C" void fn_021a73c8(void** holder) {
    int value;

    fn_021aac34(holder);
    void* target = fn_037966a8(*holder);
    value = 3;
    fn_02b61634((reinterpret_cast<HolderMemberView*>(holder))->member, target, &value);
}

extern "C" void fn_021aad10(int);

extern "C" void fn_02b616bc(void*, void*);

extern "C" void fn_02b616f0(void*, void*);

extern "C" void fn_021a7418(void** holder) {
    void* key = *holder;

    fn_02b616f0((reinterpret_cast<HolderMemberView*>(holder))->member, key);
    fn_02b616bc((reinterpret_cast<HolderMemberView*>(holder))->member, fn_037966a8(key));
    fn_021aad10((int)holder);
}

extern "C" unsigned data_104a81b0;

extern "C" float data_104a81b4;

extern "C" float data_104a81b8;

extern "C" unsigned data_104a81bc;

extern "C" const float data_1003e834;

extern "C" const float data_1003e838;

extern "C" void fn_021a7478() {
    data_104a81b0 = 0;
    data_104a81b4 = data_1003e834;
    data_104a81b8 = data_1003e838;
    data_104a81bc = 0x8004efu;
}

extern "C" bool fn_021a74b8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021a74c4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021a74d0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021a74dc(void* p) { return false; }

extern "C" bool fn_021a74e4(void* p) { return false; }

extern "C" bool fn_021a74ec(void* p) { return true; }

extern "C" bool fn_021a74f4(void* p) { return false; }

extern "C" bool fn_021a74fc(void* p) { return false; }

extern "C" bool fn_021a7504(void* p) { return true; }

extern "C" void* fn_021a7510(void*, void*) { return 0; }

extern "C" int fn_021a7518(const void*) { return 0; }

extern "C" bool fn_021a7520(void* p) { return true; }

extern "C" void* fn_021a7528(const void*) { return 0; }

extern "C" bool fn_021a7530(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021a7544(void*) {}

extern "C" void* fn_021a7548(const void*, unsigned int) { return 0; }

extern "C" bool fn_021a7550(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104883b4, data_104883b8, data_1003e824, Pointer,
                            data_104883ac, data_104883b0, data_1003e814, Pointer, data_10485ed4,
                            data_10486d3c, data_1003e804, Pointer, data_10485ed0, data_10486d38,
                            data_1003e7f4);

extern "C" bool fn_021a7558(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
