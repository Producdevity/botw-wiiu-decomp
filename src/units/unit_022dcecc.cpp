#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022db448(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_022db49c(void* p) { return true; }

extern "C" bool fn_022dd0f4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_022dd138(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_022dd17c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_022dd1c0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022dd1cc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022dd1d8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022dd1e4(void* p) { return false; }

extern "C" bool fn_022dd1ec(void* p) { return false; }

extern "C" bool fn_022dd1f4(void* p) { return true; }

extern "C" bool fn_022dd1fc(void* p) { return false; }

extern "C" bool fn_022dd204(void* p) { return false; }

extern "C" bool fn_022dd20c(void* p) { return true; }

extern "C" void* fn_022dd218(void*, void*) { return 0; }

extern "C" int fn_022dd220(const void*) { return 0; }

extern "C" bool fn_022dd228(void* p) { return true; }

extern "C" void* fn_022dd230(const void*) { return 0; }

extern "C" bool fn_022dd238(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022dd24c(void*) {}

extern "C" void* fn_022dd250(const void*, unsigned int) { return 0; }

extern "C" bool fn_022dd708(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489908, data_10489904, data_10078294, Token,
                            data_10485ed4, data_10486d3c, data_10078284, Token, data_10485ed0,
                            data_10486d38, data_10078274);

extern "C" bool fn_022dd710(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
