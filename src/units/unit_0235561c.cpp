#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0235532c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02355380(void*, void*) { return true; }

extern "C" void fn_02355388(void* object) {
    *(unsigned char*)((char*)object + 20) = 0;
    *(unsigned char*)((char*)object + 21) = 0;
}

extern "C" void fn_023554b0(void*) {}

extern "C" bool fn_02355830(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02355874(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02355880(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0235588c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02355898(void*) { return false; }

extern "C" bool fn_023558a0(void*) { return false; }

extern "C" bool fn_023558a8(void* p) { return true; }

extern "C" bool fn_023558b0(void* p) { return false; }

extern "C" bool fn_023558b8(void* p) { return false; }

extern "C" bool fn_023558c0(void*) { return true; }

extern "C" void fn_023558c8(void*) {}

extern "C" void* fn_023558cc(void*, void*) { return 0; }

extern "C" int fn_023558d4(const void*) { return 0; }

extern "C" bool fn_023558dc(void*, void*, void*) { return true; }

extern "C" void* fn_023558e4(const void*) { return 0; }

extern "C" bool fn_023558ec(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02355900(void*) {}

extern "C" void* fn_02355904(const void*, unsigned int) { return 0; }

extern "C" bool fn_02355a9c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a04c, data_1048a050, data_1008d1a8, Token,
                            data_10485ed4, data_10486d3c, data_1008d198, Token, data_10485ed0,
                            data_10486d38, data_1008d188);

extern "C" bool fn_02355aa4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
