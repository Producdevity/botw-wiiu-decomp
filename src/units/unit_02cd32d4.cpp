#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cd2c8c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02cd2ce0(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d80bc[];

extern "C" void* fn_02cd2ce8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101d80bc;
    return storage;
}

extern "C" void fn_02d7af44(void*, void*);

extern "C" void fn_030ea2cc(void*);

extern "C" bool fn_0370e3bc(void*, int, int);

extern "C" const unsigned char data_10549dd0[];

namespace {
struct Inner {
    char padding_0[0x394];
    void* value_394;
};
} // namespace

extern "C" void fn_02cd3240(void** handle) {
    fn_02d7af44(*handle, (void*)data_10549dd0);
    if (fn_0370e3bc(((Inner*)*handle)->value_394, 0, 0) != 0) {
        fn_030ea2cc(handle);
    }
}

extern "C" bool fn_02cd34fc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cd3508(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cd3514(void*) { return false; }

extern "C" bool fn_02cd351c(void*) { return false; }

extern "C" bool fn_02cd3524(void* p) { return true; }

extern "C" bool fn_02cd352c(void*, void*) { return true; }

extern "C" bool fn_02cd3538(void* p) { return false; }

extern "C" bool fn_02cd3540(void* p) { return false; }

extern "C" bool fn_02cd3548(void*) { return true; }

extern "C" void fn_02cd3550(void*) {}

extern "C" void* fn_02cd3554(void*, void*) { return 0; }

extern "C" int fn_02cd355c(const void*) { return 0; }

extern "C" bool fn_02cd3564(void*, void*, void*) { return true; }

extern "C" void* fn_02cd356c(const void*) { return 0; }

extern "C" bool fn_02cd3574(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cd3588(void*) {}

extern "C" void* fn_02cd358c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cd3594(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10490010, data_104910b0, data_101d8084, Pointer,
                            data_1048999c, data_104899a0, data_101d8074, Pointer, data_10487130,
                            data_10487158, data_101d8064, Token, data_10485ed4, data_10486d3c,
                            data_101d8054, Token, data_10485ed0, data_10486d38, data_101d8044);

extern "C" bool fn_02cd359c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
