#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_032b8fd8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_032b909c(void* p) { return true; }

extern "C" unsigned data_1054d164;

extern "C" float data_1054d168;

extern "C" float data_1054d16c;

extern "C" unsigned data_1054d170;

extern "C" const float data_102a62d0;

extern "C" const float data_102a62d4;

extern "C" void fn_032b9348() {
    data_1054d164 = 0;
    data_1054d168 = data_102a62d0;
    data_1054d16c = data_102a62d4;
    data_1054d170 = 0x8004efu;
}

extern "C" bool fn_032b9388(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032b9394(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032b93a0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032b93ac(void* p) { return false; }

extern "C" bool fn_032b93b4(void* p) { return false; }

extern "C" bool fn_032b93c4(void* p) { return false; }

extern "C" bool fn_032b93cc(void* p) { return false; }

extern "C" bool fn_032b93d4(void* p) { return true; }

extern "C" void* fn_032b93e0(void*, void*) { return 0; }

extern "C" int fn_032b93e8(const void*) { return 0; }

extern "C" bool fn_032b93f0(void* p) { return true; }

extern "C" void* fn_032b93f8(const void*) { return 0; }

extern "C" bool fn_032b9400(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032b9414(void*) {}

extern "C" void* fn_032b9418(const void*, unsigned int) { return 0; }

extern "C" bool fn_032b95d4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fd98, data_10492ca4, data_102a62a8, Token,
                            data_10485ed4, data_10486d3c, data_102a6298, Token, data_10485ed0,
                            data_10486d38, data_102a6288);

extern "C" bool fn_032b95dc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
