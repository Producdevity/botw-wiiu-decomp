#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02220964(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_022209b8(void* p) { return true; }

extern "C" bool fn_022211f8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0222123c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02221248(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02221254(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02221260(void* p) { return false; }

extern "C" bool fn_02221268(void* p) { return false; }

extern "C" bool fn_02221270(void* p) { return true; }

extern "C" bool fn_02221278(void* p) { return false; }

extern "C" bool fn_02221280(void* p) { return false; }

extern "C" bool fn_02221288(void* p) { return true; }

extern "C" void* fn_02221294(void*, void*) { return 0; }

extern "C" int fn_0222129c(const void*) { return 0; }

extern "C" bool fn_022212a4(void* p) { return true; }

extern "C" void* fn_022212ac(const void*) { return 0; }

extern "C" bool fn_022212b4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022212c8(void*) {}

extern "C" void* fn_022212cc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02221464(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488ddc, data_10488de0, data_10059a98, Token,
                            data_10485ed4, data_10486d3c, data_10059a88, Token, data_10485ed0,
                            data_10486d38, data_10059a78);

extern "C" bool fn_0222146c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
