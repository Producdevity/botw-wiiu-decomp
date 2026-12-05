#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023a4390(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023a43e4(void* p) { return true; }

extern "C" unsigned data_104bf84c;

extern "C" float data_104bf850;

extern "C" float data_104bf854;

extern "C" unsigned data_104bf858;

extern "C" const float data_1009ae70;

extern "C" const float data_1009ae74;

extern "C" void fn_023a4590() {
    data_104bf84c = 0;
    data_104bf850 = data_1009ae70;
    data_104bf854 = data_1009ae74;
    data_104bf858 = 0x8004efu;
}

extern "C" bool fn_023a45d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023a45dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023a45e8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023a45f4(void* p) { return false; }

extern "C" bool fn_023a45fc(void* p) { return false; }

extern "C" bool fn_023a4604(void* p) { return true; }

extern "C" bool fn_023a460c(void* p) { return false; }

extern "C" bool fn_023a4614(void* p) { return false; }

extern "C" bool fn_023a461c(void* p) { return true; }

extern "C" void* fn_023a4628(void*, void*) { return 0; }

extern "C" int fn_023a4630(const void*) { return 0; }

extern "C" bool fn_023a4638(void* p) { return true; }

extern "C" void* fn_023a4640(const void*) { return 0; }

extern "C" bool fn_023a4648(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023a465c(void*) {}

extern "C" void* fn_023a4660(const void*, unsigned int) { return 0; }

extern "C" bool fn_023a4668(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a4d4, data_1048a4d8, data_1009ae24, Token,
                            data_10485ed4, data_10486d3c, data_1009ae14, Token, data_10485ed0,
                            data_10486d38, data_1009ae04);

extern "C" bool fn_023a4670(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
