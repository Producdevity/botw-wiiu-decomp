#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022fd1a4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_022fd1f8(void* p) { return true; }

extern "C" unsigned data_104b619c;

extern "C" float data_104b61a0;

extern "C" float data_104b61a4;

extern "C" unsigned data_104b61a8;

extern "C" const float data_1007d74c;

extern "C" const float data_1007d750;

extern "C" void fn_022fd7b4() {
    data_104b619c = 0;
    data_104b61a0 = data_1007d74c;
    data_104b61a4 = data_1007d750;
    data_104b61a8 = 0x8004efu;
}

extern "C" bool fn_022fd7f4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_022fd838(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022fd844(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022fd850(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022fd85c(void* p) { return false; }

extern "C" bool fn_022fd864(void* p) { return false; }

extern "C" bool fn_022fd86c(void* p) { return true; }

extern "C" bool fn_022fd874(void* p) { return false; }

extern "C" bool fn_022fd87c(void* p) { return false; }

extern "C" bool fn_022fd884(void* p) { return true; }

extern "C" void* fn_022fd890(void*, void*) { return 0; }

extern "C" int fn_022fd898(const void*) { return 0; }

extern "C" bool fn_022fd8a0(void* p) { return true; }

extern "C" void* fn_022fd8a8(const void*) { return 0; }

extern "C" bool fn_022fd8b0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022fd8c4(void*) {}

extern "C" void* fn_022fd8c8(const void*, unsigned int) { return 0; }

extern "C" bool fn_022fda60(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489b10, data_10489b0c, data_1007d710, Token,
                            data_10485ed4, data_10486d3c, data_1007d700, Token, data_10485ed0,
                            data_10486d38, data_1007d6f0);

extern "C" bool fn_022fda68(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
