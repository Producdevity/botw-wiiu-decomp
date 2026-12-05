#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021c4d68(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_021c4e28(void* p) { return true; }

extern "C" unsigned data_104a9a04;

extern "C" float data_104a9a08;

extern "C" float data_104a9a0c;

extern "C" unsigned data_104a9a10;

extern "C" const float data_10043e40;

extern "C" const float data_10043e44;

extern "C" void fn_021c52ec() {
    data_104a9a04 = 0;
    data_104a9a08 = data_10043e40;
    data_104a9a0c = data_10043e44;
    data_104a9a10 = 0x8004efu;
}

extern "C" bool fn_021c532c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_021c5370(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_021c53b4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021c53c0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021c53cc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021c53d8(void* p) { return false; }

extern "C" bool fn_021c53e0(void* p) { return false; }

extern "C" bool fn_021c53f0(void* p) { return false; }

extern "C" bool fn_021c53f8(void* p) { return false; }

extern "C" bool fn_021c5400(void* p) { return true; }

extern "C" void* fn_021c540c(void*, void*) { return 0; }

extern "C" int fn_021c5414(const void*) { return 0; }

extern "C" bool fn_021c541c(void* p) { return true; }

extern "C" void* fn_021c5424(const void*) { return 0; }

extern "C" bool fn_021c542c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021c5440(void*) {}

extern "C" void* fn_021c5444(const void*, unsigned int) { return 0; }

extern "C" bool fn_021c5920(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104885a0, data_104885a4, data_10043dfc, Token,
                            data_10485ed4, data_10486d3c, data_10043dec, Token, data_10485ed0,
                            data_10486d38, data_10043ddc);

extern "C" bool fn_021c5928(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
