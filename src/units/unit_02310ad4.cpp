#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10082748[];

extern "C" void* fn_023109cc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10082748;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02310a30(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

typedef int s32;

extern "C" void fn_02a0f7d0(void*, void*, void*);

extern "C" void fn_02ebf540(void*);

extern "C" void* data_10469978;

extern "C" void* data_104636b0;

extern "C" s32 fn_02310a84(void) {
    if ((void*)data_10469978 != 0) {
        fn_02ebf540(data_10469978);
    }
    if ((void*)data_104636b0 != 0) {
        fn_02a0f7d0(data_104636b0, 0, 0);
    }
    return 1;
}

extern "C" bool fn_02310ce8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02310cf4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02310d00(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02310d0c(void*) { return false; }

extern "C" bool fn_02310d14(void*) { return false; }

extern "C" bool fn_02310d1c(void*, void*) { return true; }

extern "C" void fn_02310d28(void*) {}

extern "C" bool fn_02310d30(void* p) { return false; }

extern "C" bool fn_02310d38(void* p) { return false; }

extern "C" bool fn_02310d40(void*) { return true; }

extern "C" void fn_02310d48(void*) {}

extern "C" void* fn_02310d4c(void*, void*) { return 0; }

extern "C" int fn_02310d54(const void*) { return 0; }

extern "C" bool fn_02310d5c(void*, void*, void*) { return true; }

extern "C" void* fn_02310d64(const void*) { return 0; }

extern "C" bool fn_02310d6c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02310d80(void*) {}

extern "C" void* fn_02310d84(const void*, unsigned int) { return 0; }

extern "C" bool fn_02310d90(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489cc8, data_10489ccc, data_10082724, Token,
                            data_10485ed4, data_10486d3c, data_10082714, Token, data_10485ed0,
                            data_10486d38, data_10082704);

extern "C" bool fn_02310d98(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
