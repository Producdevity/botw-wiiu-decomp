#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_022e176c(void* object, unsigned flags);

extern "C" void fn_0240cad4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_022e176c, 0, 0>(object, release_flags);
}

extern "C" bool fn_0240d5d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0240d5dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0240d5e8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0240d5f4(void* p) { return false; }

extern "C" bool fn_0240d5fc(void* p) { return false; }

extern "C" bool fn_0240d604(void* p) { return true; }

extern "C" bool fn_0240d60c(void* p) { return false; }

extern "C" bool fn_0240d614(void* p) { return false; }

extern "C" bool fn_0240d61c(void* p) { return true; }

extern "C" void* fn_0240d628(void*, void*) { return 0; }

extern "C" int fn_0240d630(const void*) { return 0; }

extern "C" bool fn_0240d638(void* p) { return true; }

extern "C" void* fn_0240d640(const void*) { return 0; }

extern "C" bool fn_0240d648(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0240d65c(void*) {}

extern "C" void* fn_0240d660(const void*, unsigned int) { return 0; }

extern "C" bool fn_0240d668(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048aa6c, data_1048aa70, data_100ac550, Pointer,
                            data_10489698, data_1048969c, data_100ac540, Pointer, data_10485ed4,
                            data_10486d3c, data_100ac530, Pointer, data_10485ed0, data_10486d38,
                            data_100ac520);

extern "C" bool fn_0240d678(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
