#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100161a0[];

extern "C" void* fn_020bd55c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100161a0;
    return storage;
}

extern "C" bool fn_020bde10(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020bde1c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020bde28(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020bde34(void*) { return false; }

extern "C" bool fn_020bde3c(void*) { return false; }

extern "C" bool fn_020bde44(void* p) { return true; }

extern "C" bool fn_020bde4c(void*, void*) { return true; }

extern "C" void fn_020bde58(void*) {}

extern "C" bool fn_020bde60(void* p) { return false; }

extern "C" bool fn_020bde68(void* p) { return false; }

extern "C" bool fn_020bde70(void*) { return true; }

extern "C" void fn_020bde78(void*) {}

extern "C" void* fn_020bde7c(void*, void*) { return 0; }

extern "C" int fn_020bde84(const void*) { return 0; }

extern "C" bool fn_020bde8c(void*, void*, void*) { return true; }

extern "C" void* fn_020bde94(const void*) { return 0; }

extern "C" bool fn_020bde9c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020bdeb0(void*) {}

extern "C" void* fn_020bdeb4(const void*, unsigned int) { return 0; }

extern "C" bool fn_020bdebc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048732c, data_10487330, data_1001613c, Token,
                            data_10485ed4, data_10486d3c, data_1001612c, Token, data_10485ed0,
                            data_10486d38, data_1001611c);

extern "C" bool fn_020bdec4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
