#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022d0e88(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_022d0edc(void* p) { return true; }

extern "C" bool fn_022d17b0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_022d17f4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022d1800(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022d180c(void* p) { return false; }

extern "C" bool fn_022d1814(void* p) { return false; }

extern "C" bool fn_022d181c(void* p) { return true; }

extern "C" bool fn_022d1824(void* p) { return false; }

extern "C" bool fn_022d182c(void* p) { return false; }

extern "C" bool fn_022d1834(void* p) { return true; }

extern "C" void* fn_022d1840(void*, void*) { return 0; }

extern "C" int fn_022d1848(const void*) { return 0; }

extern "C" bool fn_022d1850(void* p) { return true; }

extern "C" void* fn_022d1858(const void*) { return 0; }

extern "C" bool fn_022d1860(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022d1874(void*) {}

extern "C" void* fn_022d1878(const void*, unsigned int) { return 0; }

extern "C" bool fn_022d1a10(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104898d4, data_104898d8, data_10077598, Token,
                            data_10485ed4, data_10486d3c, data_10077588, Token, data_10485ed0,
                            data_10486d38, data_10077578);

extern "C" bool fn_022d1a18(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
