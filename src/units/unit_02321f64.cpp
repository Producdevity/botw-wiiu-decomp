#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02321d48(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02321df4(void*, void*) { return true; }

extern "C" unsigned data_104b951c;

extern "C" float data_104b9520;

extern "C" float data_104b9524;

extern "C" unsigned data_104b9528;

extern "C" const float data_10085fbc;

extern "C" const float data_10085fc0;

extern "C" void fn_02321f64() {
    data_104b951c = 0;
    data_104b9520 = data_10085fbc;
    data_104b9524 = data_10085fc0;
    data_104b9528 = 0x8004efu;
}

extern "C" bool fn_02321fa4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02321fe8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02321ff4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02322000(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0232200c(void*) { return false; }

extern "C" bool fn_02322014(void*) { return false; }

extern "C" void fn_02322020(void*) {}

extern "C" bool fn_02322024(void* p) { return false; }

extern "C" bool fn_0232202c(void* p) { return false; }

extern "C" bool fn_02322034(void*) { return true; }

extern "C" void fn_0232203c(void*) {}

extern "C" void* fn_02322040(void*, void*) { return 0; }

extern "C" int fn_02322048(const void*) { return 0; }

extern "C" bool fn_02322050(void*, void*, void*) { return true; }

extern "C" void* fn_02322058(const void*) { return 0; }

extern "C" bool fn_02322060(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02322074(void*) {}

extern "C" void* fn_02322078(const void*, unsigned int) { return 0; }

extern "C" bool fn_02322214(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489e10, data_10489e14, data_10085f98, Token,
                            data_10485ed4, data_10486d3c, data_10085f88, Token, data_10485ed0,
                            data_10486d38, data_10085f78);

extern "C" bool fn_0232221c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
