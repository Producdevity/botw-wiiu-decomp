#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022ce288(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_0211bb00(void* object, unsigned flags);

extern "C" void fn_022ce36c(void* object, unsigned flags) {
    teardown::destroy<fn_0211bb00, 0, 0>(object, flags);
}

extern "C" void fn_0211bedc(int);

extern "C" void fn_022ce464(int value) { fn_0211bedc(value); }

extern "C" unsigned data_104b43dc;

extern "C" float data_104b43e0;

extern "C" float data_104b43e4;

extern "C" unsigned data_104b43e8;

extern "C" const float data_10076f04;

extern "C" const float data_10076f08;

extern "C" void fn_022ce490() {
    data_104b43dc = 0;
    data_104b43e0 = data_10076f04;
    data_104b43e4 = data_10076f08;
    data_104b43e8 = 0x8004efu;
}

extern "C" bool fn_022ce4d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022ce4dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022ce4e8(void* p) { return false; }

extern "C" bool fn_022ce4f0(void* p) { return false; }

extern "C" bool fn_022ce4f8(void* p) { return true; }

extern "C" bool fn_022ce500(void* p) { return false; }

extern "C" bool fn_022ce508(void* p) { return false; }

extern "C" bool fn_022ce510(void* p) { return true; }

extern "C" void* fn_022ce51c(void*, void*) { return 0; }

extern "C" int fn_022ce524(const void*) { return 0; }

extern "C" bool fn_022ce52c(void* p) { return true; }

extern "C" void* fn_022ce534(const void*) { return 0; }

extern "C" bool fn_022ce53c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022ce550(void*) {}

extern "C" void* fn_022ce554(const void*, unsigned int) { return 0; }

extern "C" bool fn_022ce55c(void*, const void*) { return true; }

extern "C" unsigned fn_022ce564(void* p) { return *(unsigned*)(*(char**)((char*)p + 24) + 0); }

extern "C" bool fn_022ce570(void* p) { return *(int*)((char*)p + 140) == 1; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104898bc, data_104898c0, data_10076ee0, Pointer,
                            data_1048710c, data_10487110, data_10076ed0, Pointer, data_10487104,
                            data_10487108, data_10076ec0, Token, data_10485ed4, data_10486d3c,
                            data_10076eb0, Token, data_10485ed0, data_10486d38, data_10076ea0);

extern "C" bool fn_022ce584(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
