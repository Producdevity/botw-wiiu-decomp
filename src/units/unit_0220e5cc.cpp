#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0221008c(void*, const void*);

extern "C" void fn_02b614e0(void*);

extern "C" unsigned char data_10054a74[];

extern "C" void* fn_0220e44c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(84);
        if (!storage)
            return storage;
    }
    fn_0221008c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10054a74;
    fn_02b614e0((char*)storage + 76);
    return storage;
}

extern "C" void fn_02b61568(void* object, unsigned flags);

extern "C" void fn_02210130(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_0220e4b8(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        fn_02b61568(static_cast<unsigned char*>(object) + 76, 2);
        fn_02210130(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_0221018c(void*);

extern "C" void fn_02b61634(void*, void*, void*);

extern "C" void* fn_037966a8(void*);

namespace {
struct HolderMemberView {
    char unknown_0[0x4C];
    char member[1];
};
} // namespace

extern "C" void fn_0220e51c(void** holder) {
    int value;

    fn_0221018c(holder);
    void* target = fn_037966a8(*holder);
    value = 3;
    fn_02b61634(reinterpret_cast<HolderMemberView*>(holder)->member, target, &value);
}

extern "C" void fn_02210af8(int);

extern "C" void fn_02b616bc(void*, void*);

extern "C" void fn_02b616f0(void*, void*);

extern "C" void fn_0220e56c(void** holder) {
    void* key = *holder;

    fn_02b616f0(reinterpret_cast<HolderMemberView*>(holder)->member, key);
    fn_02b616bc(reinterpret_cast<HolderMemberView*>(holder)->member, fn_037966a8(key));
    fn_02210af8((int)holder);
}

extern "C" unsigned data_104acac0;

extern "C" float data_104acac4;

extern "C" float data_104acac8;

extern "C" unsigned data_104acacc;

extern "C" const float data_10054a6c;

extern "C" const float data_10054a70;

extern "C" void fn_0220e5cc() {
    data_104acac0 = 0;
    data_104acac4 = data_10054a6c;
    data_104acac8 = data_10054a70;
    data_104acacc = 0x8004efu;
}

extern "C" bool fn_0220e60c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0220e618(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0220e624(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0220e630(void* p) { return false; }

extern "C" bool fn_0220e638(void* p) { return false; }

extern "C" bool fn_0220e640(void* p) { return true; }

extern "C" bool fn_0220e648(void* p) { return false; }

extern "C" bool fn_0220e650(void* p) { return false; }

extern "C" bool fn_0220e658(void* p) { return true; }

extern "C" void* fn_0220e664(void*, void*) { return 0; }

extern "C" int fn_0220e66c(const void*) { return 0; }

extern "C" bool fn_0220e674(void* p) { return true; }

extern "C" void* fn_0220e67c(const void*) { return 0; }

extern "C" bool fn_0220e684(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0220e698(void*) {}

extern "C" void* fn_0220e69c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0220e6a4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488ba0, data_10488ba4, data_10054a5c, Pointer,
                            data_10488b98, data_10488b9c, data_10054a4c, Pointer, data_10485ed4,
                            data_10486d3c, data_10054a3c, Pointer, data_10485ed0, data_10486d38,
                            data_10054a2c);

extern "C" bool fn_0220e6ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
