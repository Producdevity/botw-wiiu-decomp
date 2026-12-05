#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021a8dac(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021a8e00(void* p) { return true; }

extern "C" bool fn_021a95f0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_021a9634(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_021a9678(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021a9684(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021a9690(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021a969c(void* p) { return false; }

extern "C" bool fn_021a96a4(void* p) { return false; }

extern "C" bool fn_021a96ac(void* p) { return true; }

extern "C" bool fn_021a96b4(void* p) { return false; }

extern "C" bool fn_021a96bc(void* p) { return false; }

extern "C" bool fn_021a96c4(void* p) { return true; }

extern "C" void* fn_021a96d0(void*, void*) { return 0; }

extern "C" int fn_021a96d8(const void*) { return 0; }

extern "C" bool fn_021a96e0(void* p) { return true; }

extern "C" void* fn_021a96e8(const void*) { return 0; }

extern "C" bool fn_021a96f0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021a9704(void*) {}

extern "C" void* fn_021a9708(const void*, unsigned int) { return 0; }

extern "C" bool fn_021a9a30(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104883d4, data_104883d8, data_1003ed4c, Token,
                            data_10485ed4, data_10486d3c, data_1003ed3c, Token, data_10485ed0,
                            data_10486d38, data_1003ed2c);

extern "C" bool fn_021a9a38(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
