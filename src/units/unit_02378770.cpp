#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023778a4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023778f8(void* p) { return true; }

extern "C" bool fn_02378888(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_023788cc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023788d8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023788e4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023788f0(void* p) { return false; }

extern "C" bool fn_023788f8(void* p) { return false; }

extern "C" bool fn_02378900(void* p) { return true; }

extern "C" bool fn_02378908(void* p) { return false; }

extern "C" bool fn_02378910(void* p) { return false; }

extern "C" bool fn_02378918(void* p) { return true; }

extern "C" void* fn_02378924(void*, void*) { return 0; }

extern "C" int fn_0237892c(const void*) { return 0; }

extern "C" bool fn_02378934(void* p) { return true; }

extern "C" void* fn_0237893c(const void*) { return 0; }

extern "C" bool fn_02378944(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02378958(void*) {}

extern "C" void* fn_0237895c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02378af4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a24c, data_1048a248, data_10092f54, Token,
                            data_10485ed4, data_10486d3c, data_10092f44, Token, data_10485ed0,
                            data_10486d38, data_10092f34);

extern "C" bool fn_02378afc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
