#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1003eee8[];

extern "C" void* fn_021a9af4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1003eee8;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021a9b58(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021a9bac(void*, void*) { return true; }

extern "C" void fn_021a9bec(void*) {}

extern "C" bool fn_021a9e08(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021a9e14(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021a9e20(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021a9e2c(void*) { return false; }

extern "C" bool fn_021a9e34(void*) { return false; }

extern "C" bool fn_021a9e3c(void* p) { return true; }

extern "C" bool fn_021a9e44(void* p) { return false; }

extern "C" bool fn_021a9e4c(void* p) { return false; }

extern "C" bool fn_021a9e54(void*) { return true; }

extern "C" void fn_021a9e5c(void*) {}

extern "C" void* fn_021a9e60(void*, void*) { return 0; }

extern "C" int fn_021a9e68(const void*) { return 0; }

extern "C" bool fn_021a9e70(void*, void*, void*) { return true; }

extern "C" void* fn_021a9e78(const void*) { return 0; }

extern "C" bool fn_021a9e80(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021a9e94(void*) {}

extern "C" void* fn_021a9e98(const void*, unsigned int) { return 0; }

extern "C" bool fn_021a9ea0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104883dc, data_104883e0, data_1003eec4, Token,
                            data_10485ed4, data_10486d3c, data_1003eeb4, Token, data_10485ed0,
                            data_10486d38, data_1003eea4);

extern "C" bool fn_021a9ea8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
