#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023a9be0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023a9c34(void* p) { return true; }

extern "C" unsigned data_104bfd30;

extern "C" float data_104bfd34;

extern "C" float data_104bfd38;

extern "C" unsigned data_104bfd3c;

extern "C" const float data_1009c6d8;

extern "C" const float data_1009c6dc;

extern "C" void fn_023aa098() {
    data_104bfd30 = 0;
    data_104bfd34 = data_1009c6d8;
    data_104bfd38 = data_1009c6dc;
    data_104bfd3c = 0x8004efu;
}

extern "C" bool fn_023aa0d8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023aa0e4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023aa0f0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023aa0fc(void* p) { return false; }

extern "C" bool fn_023aa104(void* p) { return false; }

extern "C" bool fn_023aa10c(void* p) { return true; }

extern "C" bool fn_023aa114(void* p) { return false; }

extern "C" bool fn_023aa11c(void* p) { return false; }

extern "C" bool fn_023aa124(void* p) { return true; }

extern "C" void* fn_023aa130(void*, void*) { return 0; }

extern "C" int fn_023aa138(const void*) { return 0; }

extern "C" bool fn_023aa140(void* p) { return true; }

extern "C" void* fn_023aa148(const void*) { return 0; }

extern "C" bool fn_023aa150(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023aa164(void*) {}

extern "C" void* fn_023aa168(const void*, unsigned int) { return 0; }

extern "C" bool fn_023aa170(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a564, data_1048a568, data_1009c650, Token,
                            data_10485ed4, data_10486d3c, data_1009c640, Token, data_10485ed0,
                            data_10486d38, data_1009c630);

extern "C" bool fn_023aa178(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
