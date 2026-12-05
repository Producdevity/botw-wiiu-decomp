#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_024153b4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_02415590(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_024155e4(void* p) { return true; }

extern "C" bool fn_0241724c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02417290(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0241729c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024172a8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_024172b4(void* p) { return false; }

extern "C" bool fn_024172bc(void* p) { return false; }

extern "C" bool fn_024172c4(void* p) { return true; }

extern "C" bool fn_024172cc(void* p) { return false; }

extern "C" bool fn_024172d4(void* p) { return false; }

extern "C" bool fn_024172dc(void* p) { return true; }

extern "C" void* fn_024172e8(void*, void*) { return 0; }

extern "C" int fn_024172f0(const void*) { return 0; }

extern "C" bool fn_024172f8(void* p) { return true; }

extern "C" void* fn_02417300(const void*) { return 0; }

extern "C" bool fn_02417308(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0241731c(void*) {}

extern "C" void* fn_02417320(const void*, unsigned int) { return 0; }

extern "C" bool fn_02417668(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ab14, data_1048ab18, data_100ae3e8, Token,
                            data_10485ed4, data_10486d3c, data_100ae3d8, Token, data_10485ed0,
                            data_10486d38, data_100ae3c8);

extern "C" bool fn_02417670(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
