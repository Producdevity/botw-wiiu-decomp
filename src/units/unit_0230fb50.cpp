#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10082354[];

extern "C" void* fn_0230f818(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10082354;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0230f87c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0230fd78(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0230fd84(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0230fd90(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0230fd9c(void*) { return false; }

extern "C" bool fn_0230fda4(void*) { return false; }

extern "C" bool fn_0230fdac(void*, void*) { return true; }

extern "C" void fn_0230fdb8(void*) {}

extern "C" bool fn_0230fdc0(void* p) { return false; }

extern "C" bool fn_0230fdc8(void* p) { return false; }

extern "C" bool fn_0230fdd0(void*) { return true; }

extern "C" void fn_0230fdd8(void*) {}

extern "C" void* fn_0230fddc(void*, void*) { return 0; }

extern "C" int fn_0230fde4(const void*) { return 0; }

extern "C" bool fn_0230fdec(void*, void*, void*) { return true; }

extern "C" void* fn_0230fdf4(const void*) { return 0; }

extern "C" bool fn_0230fdfc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0230fe10(void*) {}

extern "C" void* fn_0230fe14(const void*, unsigned int) { return 0; }

extern "C" bool fn_0230fe20(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489cb4, data_10489cb0, data_10082304, Token,
                            data_10485ed4, data_10486d3c, data_100822f4, Token, data_10485ed0,
                            data_10486d38, data_100822e4);

extern "C" bool fn_0230fe28(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
