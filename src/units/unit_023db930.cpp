#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023daaf0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023dab44(void* p) { return true; }

extern "C" bool fn_023dbb78(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_023dbbbc(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_023dbbc8(void* p) { return false; }

extern "C" bool fn_023dbbd0(void* p) { return false; }

extern "C" bool fn_023dbbd8(void* p) { return true; }

extern "C" bool fn_023dbbe0(void* p) { return false; }

extern "C" bool fn_023dbbe8(void* p) { return false; }

extern "C" bool fn_023dbbf0(void* p) { return true; }

extern "C" void* fn_023dbbfc(void*, void*) { return 0; }

extern "C" int fn_023dbc04(const void*) { return 0; }

extern "C" bool fn_023dbc0c(void* p) { return true; }

extern "C" void* fn_023dbc14(const void*) { return 0; }

extern "C" bool fn_023dbc1c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023dbc30(void*) {}

extern "C" void* fn_023dbc34(const void*, unsigned int) { return 0; }

extern "C" bool fn_023dbdcc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a7cc, data_1048a7c8, data_100a4870, Token,
                            data_10485ed4, data_10486d3c, data_100a4860, Token, data_10485ed0,
                            data_10486d38, data_100a4850);

extern "C" bool fn_023dbdd4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
