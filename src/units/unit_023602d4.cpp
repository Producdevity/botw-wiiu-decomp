#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0235fe6c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0235fec0(void* p) { return true; }

extern "C" bool fn_023604fc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02360540(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02360584(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02360590(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0236059c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023605a8(void* p) { return false; }

extern "C" bool fn_023605b0(void* p) { return false; }

extern "C" bool fn_023605b8(void* p) { return true; }

extern "C" bool fn_023605c0(void* p) { return false; }

extern "C" bool fn_023605c8(void* p) { return false; }

extern "C" bool fn_023605d0(void* p) { return true; }

extern "C" void* fn_023605dc(void*, void*) { return 0; }

extern "C" int fn_023605e4(const void*) { return 0; }

extern "C" bool fn_023605ec(void* p) { return true; }

extern "C" void* fn_023605f4(const void*) { return 0; }

extern "C" bool fn_023605fc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02360610(void*) {}

extern "C" void* fn_02360614(const void*, unsigned int) { return 0; }

extern "C" bool fn_0236093c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a0e4, data_1048a0e8, data_1008f1b4, Token,
                            data_10485ed4, data_10486d3c, data_1008f1a4, Token, data_10485ed0,
                            data_10486d38, data_1008f194);

extern "C" bool fn_02360944(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
