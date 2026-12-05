#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10011f74[];

extern "C" void* fn_02091988(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10011f74;
    *(unsigned*)((char*)storage + 16) = -1;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020919f4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02091a48(void* p) { return true; }

extern "C" void fn_02091a68() {}

extern "C" void fn_0383eb84(void*, int, void*);

extern "C" void fn_0383ec68(void*, int, int, void*);

extern "C" void fn_02091c78(void** self, int value) {
    void** owner = self;
    fn_0383eb84(*owner, 0x1B, 0);
    if (owner != 0) {
        fn_0383ec68(*owner, 0x1C, value, 0);
    }
}

extern "C" bool fn_02091f18(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02091f24(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02091f30(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02091f3c(void*) { return false; }

extern "C" bool fn_02091f44(void*) { return false; }

extern "C" bool fn_02091f4c(void* p) { return true; }

extern "C" bool fn_02091f54(void* p) { return false; }

extern "C" bool fn_02091f5c(void* p) { return false; }

extern "C" bool fn_02091f64(void*) { return true; }

extern "C" void fn_02091f6c(void*) {}

extern "C" void* fn_02091f70(void*, void*) { return 0; }

extern "C" int fn_02091f78(const void*) { return 0; }

extern "C" bool fn_02091f80(void*, void*, void*) { return true; }

extern "C" void* fn_02091f88(const void*) { return 0; }

extern "C" bool fn_02091f90(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02091fa4(void*) {}

extern "C" void* fn_02091fa8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02091fb0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486e14, data_10486e18, data_10011ef0, Token,
                            data_10485ed4, data_10486d3c, data_10011ee0, Token, data_10485ed0,
                            data_10486d38, data_10011ed0);

extern "C" bool fn_02091fb8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
