#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022da2c0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_022da314(void* p) { return true; }

extern "C" bool fn_022daffc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_022db040(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022db04c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022db058(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022db064(void* p) { return false; }

extern "C" bool fn_022db06c(void* p) { return false; }

extern "C" bool fn_022db074(void* p) { return true; }

extern "C" bool fn_022db07c(void* p) { return false; }

extern "C" bool fn_022db084(void* p) { return false; }

extern "C" bool fn_022db08c(void* p) { return true; }

extern "C" void* fn_022db098(void*, void*) { return 0; }

extern "C" int fn_022db0a0(const void*) { return 0; }

extern "C" bool fn_022db0a8(void* p) { return true; }

extern "C" void* fn_022db0b0(const void*) { return 0; }

extern "C" bool fn_022db0b8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022db0cc(void*) {}

extern "C" void* fn_022db0d0(const void*, unsigned int) { return 0; }

extern "C" bool fn_022db268(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104898fc, data_10489900, data_10078048, Token,
                            data_10485ed4, data_10486d3c, data_10078038, Token, data_10485ed0,
                            data_10486d38, data_10078028);

extern "C" bool fn_022db270(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
