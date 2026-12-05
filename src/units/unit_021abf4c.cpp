#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021aba50(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021abaa4(void*, void*) { return true; }

extern "C" int fn_035fda08(void*);

extern "C" void fn_035ff004(void*);

extern "C" void* data_1047b054;

extern "C" void fn_021abd98(void) {
    void* manager = data_1047b054;
    if ((manager != 0) && (fn_035fda08(manager) != 0)) {
        fn_035ff004(manager);
    }
}

extern "C" bool fn_021ac160(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_021ac1a4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021ac1b0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021ac1bc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021ac1c8(void*) { return false; }

extern "C" bool fn_021ac1d0(void*) { return false; }

extern "C" bool fn_021ac1d8(void* p) { return true; }

extern "C" bool fn_021ac1e0(void* p) { return false; }

extern "C" bool fn_021ac1e8(void* p) { return false; }

extern "C" bool fn_021ac1f0(void*) { return true; }

extern "C" void fn_021ac1f8(void*) {}

extern "C" void* fn_021ac1fc(void*, void*) { return 0; }

extern "C" int fn_021ac204(const void*) { return 0; }

extern "C" bool fn_021ac20c(void*, void*, void*) { return true; }

extern "C" void* fn_021ac214(const void*) { return 0; }

extern "C" bool fn_021ac21c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021ac230(void*) {}

extern "C" void* fn_021ac234(const void*, unsigned int) { return 0; }

extern "C" bool fn_021ac3cc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104883ec, data_104883f0, data_1003f314, Token,
                            data_10485ed4, data_10486d3c, data_1003f304, Token, data_10485ed0,
                            data_10486d38, data_1003f2f4);

extern "C" bool fn_021ac3d4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
