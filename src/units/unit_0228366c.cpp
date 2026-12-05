#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" float fn_02281d30(void* p) { return *(float*)(*(char**)((char*)p + 104) + 0); }

extern "C" unsigned fn_02281d3c(void* p) { return *(unsigned*)((char*)p + 108); }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02281e58(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02281eac(void* p) { return true; }

extern "C" bool fn_022836c0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02283704(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02283710(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0228371c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02283728(void* p) { return false; }

extern "C" bool fn_02283730(void* p) { return false; }

extern "C" bool fn_02283738(void* p) { return true; }

extern "C" bool fn_02283740(void* p) { return false; }

extern "C" bool fn_02283748(void* p) { return false; }

extern "C" bool fn_02283750(void* p) { return true; }

extern "C" void* fn_0228375c(void*, void*) { return 0; }

extern "C" int fn_02283764(const void*) { return 0; }

extern "C" bool fn_0228376c(void* p) { return true; }

extern "C" void* fn_02283774(const void*) { return 0; }

extern "C" bool fn_0228377c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02283790(void*) {}

extern "C" void* fn_02283794(const void*, unsigned int) { return 0; }

extern "C" bool fn_0228392c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487478, data_1048747c, data_1006c258, Token,
                            data_10485ed4, data_10486d3c, data_1006c238, Token, data_10485ed0,
                            data_10486d38, data_1006c228);

extern "C" bool fn_02283934(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" const float data_1006c268;

extern "C" float fn_022839f0(void* p) { return data_1006c268; }
