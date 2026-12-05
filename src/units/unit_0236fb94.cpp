#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10091ba0[];

extern "C" void* fn_0236f8dc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10091ba0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0236f940(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0236fb88(void*, void*) { return true; }

extern "C" bool fn_0236fdbc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0236fdc8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0236fdd4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0236fde0(void*) { return false; }

extern "C" bool fn_0236fde8(void*) { return false; }

extern "C" void fn_0236fdf4(void*) {}

extern "C" bool fn_0236fdf8(void* p) { return false; }

extern "C" bool fn_0236fe00(void* p) { return false; }

extern "C" bool fn_0236fe08(void*) { return true; }

extern "C" void fn_0236fe10(void*) {}

extern "C" void* fn_0236fe14(void*, void*) { return 0; }

extern "C" int fn_0236fe1c(const void*) { return 0; }

extern "C" bool fn_0236fe24(void*, void*, void*) { return true; }

extern "C" void* fn_0236fe2c(const void*) { return 0; }

extern "C" bool fn_0236fe34(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0236fe48(void*) {}

extern "C" void* fn_0236fe4c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0236fe58(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a1e0, data_1048a1e4, data_10091b6c, Token,
                            data_10485ed4, data_10486d3c, data_10091b5c, Token, data_10485ed0,
                            data_10486d38, data_10091b4c);

extern "C" bool fn_0236fe60(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
