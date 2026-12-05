#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1006a9a4[];

extern "C" void* fn_0227a2a0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1006a9a4;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0227a304(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0227a560(void*, void*) { return true; }

extern "C" bool fn_0227a5c0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0227a5cc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0227a5d8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0227a5e4(void*) { return false; }

extern "C" bool fn_0227a5ec(void*) { return false; }

extern "C" void fn_0227a5f8(void*) {}

extern "C" bool fn_0227a5fc(void* p) { return false; }

extern "C" bool fn_0227a604(void* p) { return false; }

extern "C" bool fn_0227a60c(void*) { return true; }

extern "C" void fn_0227a614(void*) {}

extern "C" void* fn_0227a618(void*, void*) { return 0; }

extern "C" int fn_0227a620(const void*) { return 0; }

extern "C" bool fn_0227a628(void*, void*, void*) { return true; }

extern "C" void* fn_0227a630(const void*) { return 0; }

extern "C" bool fn_0227a638(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0227a64c(void*) {}

extern "C" void* fn_0227a650(const void*, unsigned int) { return 0; }

extern "C" bool fn_0227a65c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104893b4, data_104893b8, data_1006a98c, Token,
                            data_10485ed4, data_10486d3c, data_1006a97c, Token, data_10485ed0,
                            data_10486d38, data_1006a96c);

extern "C" bool fn_0227a664(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
