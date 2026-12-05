#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cd26cc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02cd2720(void* p) { return *((unsigned char*)p + 16); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d7f3c[];

extern "C" void* fn_02cd2728(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101d7f3c;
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

extern "C" void fn_02cd27f0(void** handle) {
    fn_02d7af44(*handle, (void*)data_10549dd0);
    if (fn_0370e3bc(((Inner*)*handle)->value_394, 0, 0) != 0) {
        fn_030ea2cc(handle);
    }
}

extern "C" bool fn_02cd2aac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cd2ab8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cd2ac4(void*) { return false; }

extern "C" bool fn_02cd2acc(void*) { return false; }

extern "C" bool fn_02cd2ad4(void* p) { return true; }

extern "C" bool fn_02cd2adc(void*, void*) { return true; }

extern "C" bool fn_02cd2ae8(void* p) { return false; }

extern "C" bool fn_02cd2af0(void* p) { return false; }

extern "C" bool fn_02cd2af8(void*) { return true; }

extern "C" void fn_02cd2b00(void*) {}

extern "C" void* fn_02cd2b04(void*, void*) { return 0; }

extern "C" int fn_02cd2b0c(const void*) { return 0; }

extern "C" bool fn_02cd2b14(void*, void*, void*) { return true; }

extern "C" void* fn_02cd2b1c(const void*) { return 0; }

extern "C" bool fn_02cd2b24(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cd2b38(void*) {}

extern "C" void* fn_02cd2b3c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cd2b44(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1049000c, data_104910ac, data_101d7f08, Pointer,
                            data_1048999c, data_104899a0, data_101d7ef8, Pointer, data_10487130,
                            data_10487158, data_101d7ee8, Token, data_10485ed4, data_10486d3c,
                            data_101d7ed8, Token, data_10485ed0, data_10486d38, data_101d7ec8);

extern "C" bool fn_02cd2b4c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
