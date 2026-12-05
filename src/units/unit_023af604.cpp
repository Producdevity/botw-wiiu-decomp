#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023aef18(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023aef6c(void* p) { return true; }

extern "C" unsigned data_104c037c;

extern "C" float data_104c0380;

extern "C" float data_104c0384;

extern "C" unsigned data_104c0388;

extern "C" const float data_1009d8bc;

extern "C" const float data_1009d8c0;

extern "C" void fn_023af604() {
    data_104c037c = 0;
    data_104c0380 = data_1009d8bc;
    data_104c0384 = data_1009d8c0;
    data_104c0388 = 0x8004efu;
}

extern "C" bool fn_023af644(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023af650(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023af65c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023af668(void* p) { return false; }

extern "C" bool fn_023af670(void* p) { return false; }

extern "C" bool fn_023af678(void* p) { return true; }

extern "C" bool fn_023af680(void* p) { return false; }

extern "C" bool fn_023af688(void* p) { return false; }

extern "C" bool fn_023af690(void* p) { return true; }

extern "C" void* fn_023af69c(void*, void*) { return 0; }

extern "C" int fn_023af6a4(const void*) { return 0; }

extern "C" bool fn_023af6ac(void* p) { return true; }

extern "C" void* fn_023af6b4(const void*) { return 0; }

extern "C" bool fn_023af6bc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023af6d0(void*) {}

extern "C" void* fn_023af6d4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023af6dc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a5dc, data_1048a5e0, data_1009d824, Token,
                            data_10485ed4, data_10486d3c, data_1009d814, Token, data_10485ed0,
                            data_10486d38, data_1009d804);

extern "C" bool fn_023af6e4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
