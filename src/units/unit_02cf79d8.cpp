#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cf7514(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02cf7568(void* p) { return true; }

extern "C" void fn_02cf7570(void*) {}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101dd1fc[];

extern "C" void* fn_02cf7574(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101dd1fc;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

namespace {
struct Inner {
    char padding_0[0x394];
    void* value_394;
};
} // namespace

extern "C" unsigned int fn_02d82148(const void*);

extern "C" bool fn_0370e3bc(void*, int, int);

extern "C" int fn_02cf75e0(void** handle) {
    if (fn_02d82148(*handle) != 0 || fn_0370e3bc(((Inner*)*handle)->value_394, 0, 0) != 0) {
        return 1;
    }
    return 0;
}

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" unsigned char data_101dd1e4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02cf7998(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101dd1e4;
    }
    fn_030e9be0(self, (char*)self + 20, &key);
}

extern "C" bool fn_02cf7c00(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02cf7c0c(void*) { return false; }

extern "C" bool fn_02cf7c14(void*) { return false; }

extern "C" bool fn_02cf7c1c(void* p) { return true; }

extern "C" bool fn_02cf7c24(void*, void*) { return true; }

extern "C" bool fn_02cf7c2c(void* p) { return false; }

extern "C" bool fn_02cf7c34(void* p) { return false; }

extern "C" bool fn_02cf7c3c(void*) { return true; }

extern "C" void fn_02cf7c44(void*) {}

extern "C" void* fn_02cf7c48(void*, void*) { return 0; }

extern "C" int fn_02cf7c50(const void*) { return 0; }

extern "C" bool fn_02cf7c58(void*, void*, void*) { return true; }

extern "C" void* fn_02cf7c60(const void*) { return 0; }

extern "C" bool fn_02cf7c68(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cf7c7c(void*) {}

extern "C" void* fn_02cf7c80(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cf7c88(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104900c0, data_10491164, data_101dd1c0, Pointer,
                            data_1048999c, data_104899a0, data_101dd1b0, Pointer, data_10487130,
                            data_10487158, data_101dd1a0, Token, data_10485ed4, data_10486d3c,
                            data_101dd190, Token, data_10485ed0, data_10486d38, data_101dd180);

extern "C" bool fn_02cf7c90(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
