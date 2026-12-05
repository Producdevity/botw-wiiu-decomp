#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0214ae08(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" void fn_0214ae5c(void* context);

extern "C" int fn_0214b174(void* context) {
    fn_0214ae5c(context);
    return true;
}

extern "C" void fn_0214b344(void*) {}

extern "C" bool fn_0214b524(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0214b568(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0214b574(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0214b580(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0214b58c(void*) { return false; }

extern "C" bool fn_0214b594(void* p) { return true; }

extern "C" bool fn_0214b59c(void* p) { return false; }

extern "C" bool fn_0214b5a4(void* p) { return false; }

extern "C" bool fn_0214b5ac(void*) { return true; }

extern "C" void* fn_0214b5b4(void*, void*) { return 0; }

extern "C" int fn_0214b5bc(const void*) { return 0; }

extern "C" bool fn_0214b5c4(void*, void*, void*) { return true; }

extern "C" void* fn_0214b5cc(const void*) { return 0; }

extern "C" bool fn_0214b5d4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0214b5e8(void*) {}

extern "C" void* fn_0214b5ec(const void*, unsigned int) { return 0; }

extern "C" bool fn_0214b784(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487d38, data_10487d3c, data_1002d928, Token,
                            data_10485ed4, data_10486d3c, data_1002d918, Token, data_10485ed0,
                            data_10486d38, data_1002d908);

extern "C" bool fn_0214b78c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
