#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0224a294(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0224a2e8(void* p) { return true; }

extern "C" unsigned fn_0224af2c(void* p) { return *(unsigned*)((char*)p + 32); }

extern "C" bool fn_0224b17c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0224b1c0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_0224b204(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0224b210(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0224b21c(void* p) { return false; }

extern "C" bool fn_0224b224(void* p) { return false; }

extern "C" bool fn_0224b22c(void* p) { return true; }

extern "C" bool fn_0224b234(void* p) { return false; }

extern "C" bool fn_0224b23c(void* p) { return false; }

extern "C" bool fn_0224b244(void* p) { return true; }

extern "C" void* fn_0224b250(void*, void*) { return 0; }

extern "C" int fn_0224b258(const void*) { return 0; }

extern "C" bool fn_0224b260(void* p) { return true; }

extern "C" void* fn_0224b268(const void*) { return 0; }

extern "C" bool fn_0224b270(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0224b284(void*) {}

extern "C" void* fn_0224b288(const void*, unsigned int) { return 0; }

extern "C" bool fn_0224b760(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488fd4, data_10488fd8, data_10060c18, Token,
                            data_10485ed4, data_10486d3c, data_10060bf8, Token, data_10485ed0,
                            data_10486d38, data_10060be8);

extern "C" bool fn_0224b768(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
