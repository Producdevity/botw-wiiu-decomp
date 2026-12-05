#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02122f30(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02122fa8(void* p) { return true; }

extern "C" bool fn_02125e64(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02125ea8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02125eec(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02125f30(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02125f74(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_02125fb8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02125fc4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02125fd0(void* p) { return false; }

extern "C" bool fn_02125fd8(void* p) { return false; }

extern "C" bool fn_02125fe0(void* p) { return true; }

extern "C" bool fn_02125fe8(void* p) { return false; }

extern "C" bool fn_02125ff0(void* p) { return true; }

extern "C" void* fn_02125ffc(void*, void*) { return 0; }

extern "C" int fn_02126004(const void*) { return 0; }

extern "C" bool fn_0212600c(void* p) { return true; }

extern "C" void* fn_02126014(const void*) { return 0; }

extern "C" bool fn_0212601c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02126030(void*) {}

extern "C" void* fn_02126034(const void*, unsigned int) { return 0; }

extern "C" bool fn_0212680c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487ab0, data_10487aac, data_10027764, Token,
                            data_10485ed4, data_10486d3c, data_10027704, Token, data_10485ed0,
                            data_10486d38, data_100276f4);

extern "C" bool fn_02126884(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
