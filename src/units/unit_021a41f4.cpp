#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1003dfcc[];

extern "C" void* fn_021a4104(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1003dfcc;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021a4168(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021a41e8(void*, void*) { return true; }

extern "C" bool fn_021a4408(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021a4414(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021a4420(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021a442c(void*) { return false; }

extern "C" bool fn_021a4434(void*) { return false; }

extern "C" void fn_021a4440(void*) {}

extern "C" bool fn_021a4444(void* p) { return false; }

extern "C" bool fn_021a444c(void* p) { return false; }

extern "C" bool fn_021a4454(void*) { return true; }

extern "C" void fn_021a445c(void*) {}

extern "C" void* fn_021a4460(void*, void*) { return 0; }

extern "C" int fn_021a4468(const void*) { return 0; }

extern "C" bool fn_021a4470(void*, void*, void*) { return true; }

extern "C" void* fn_021a4478(const void*) { return 0; }

extern "C" bool fn_021a4480(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021a4494(void*) {}

extern "C" void* fn_021a4498(const void*, unsigned int) { return 0; }

extern "C" bool fn_021a44a4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488380, data_10488384, data_1003dfa8, Token,
                            data_10485ed4, data_10486d3c, data_1003df98, Token, data_10485ed0,
                            data_10486d38, data_1003df88);

extern "C" bool fn_021a44ac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
