#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d4070[];

extern "C" void* fn_02caf764(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101d4070;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02caf7d0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

typedef unsigned char u8;

typedef int s32;

extern "C" void fn_02d52714(void*, int, int, void*, void*, void*);

extern "C" const unsigned char data_10549dd0[];

namespace {
struct OwnerValueNotifier {
    void* owner;
    char unknown_4[0x10];
    u8* value;
};
} // namespace

extern "C" s32 fn_02caf824(void* object) {
    fn_02d52714(static_cast<OwnerValueNotifier*>(object)->owner,
                *static_cast<OwnerValueNotifier*>(object)->value, 0,
                const_cast<void*>(static_cast<const void*>(data_10549dd0)), 0,
                const_cast<void*>(static_cast<const void*>(data_10549dd0)));
    return 1;
}

extern "C" bool fn_02caf868(void*, void*) { return true; }

extern "C" bool fn_02cafc00(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02cafc44(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cafc50(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cafc5c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02cafc68(void*) { return false; }

extern "C" bool fn_02cafc70(void*) { return false; }

extern "C" bool fn_02cafc78(void* p) { return false; }

extern "C" bool fn_02cafc80(void* p) { return false; }

extern "C" bool fn_02cafc88(void*) { return true; }

extern "C" void fn_02cafc90(void*) {}

extern "C" void* fn_02cafc94(void*, void*) { return 0; }

extern "C" int fn_02cafc9c(const void*) { return 0; }

extern "C" bool fn_02cafca4(void*, void*, void*) { return true; }

extern "C" void* fn_02cafcac(const void*) { return 0; }

extern "C" bool fn_02cafcb4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cafcc8(void*) {}

extern "C" void* fn_02cafccc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cafe64(void*, const void*) { return true; }

extern "C" void fn_02cafe70(void*) {}

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ffac, data_1049104c, data_101d4044, Pointer,
                            data_1048999c, data_104899a0, data_101d4034, Pointer, data_10487130,
                            data_10487158, data_101d4024, Token, data_10485ed4, data_10486d3c,
                            data_101d4014, Token, data_10485ed0, data_10486d38, data_101d4004);

extern "C" bool fn_02cafe74(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
