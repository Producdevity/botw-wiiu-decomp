#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_032baa98(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_032baaec(void*, void*) { return true; }

extern "C" void fn_032babc4(void*) {}

extern "C" bool fn_032bad30(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_032bad74(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032bad80(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032bad8c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032bad98(void*) { return false; }

extern "C" bool fn_032bada0(void*) { return false; }

extern "C" bool fn_032bada8(void* p) { return true; }

extern "C" bool fn_032badb0(void* p) { return false; }

extern "C" bool fn_032badb8(void* p) { return false; }

extern "C" bool fn_032badc0(void*) { return true; }

extern "C" void fn_032badc8(void*) {}

extern "C" void* fn_032badcc(void*, void*) { return 0; }

extern "C" int fn_032badd4(const void*) { return 0; }

extern "C" bool fn_032baddc(void*, void*, void*) { return true; }

extern "C" void* fn_032bade4(const void*) { return 0; }

extern "C" bool fn_032badec(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032bae00(void*) {}

extern "C" void* fn_032bae04(const void*, unsigned int) { return 0; }

extern "C" bool fn_032baf9c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fda8, data_10492cb4, data_102a67d0, Token,
                            data_10485ed4, data_10486d3c, data_102a67c0, Token, data_10485ed0,
                            data_10486d38, data_102a67b0);

extern "C" bool fn_032bafa4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_032bb144(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_032bb1e4(void* p) { return true; }

extern "C" unsigned data_1054d1a8;

extern "C" float data_1054d1ac;

extern "C" float data_1054d1b0;

extern "C" unsigned data_1054d1b4;

extern "C" const float data_102a6954;

extern "C" const float data_102a6958;

extern "C" void fn_032bb5b0() {
    data_1054d1a8 = 0;
    data_1054d1ac = data_102a6954;
    data_1054d1b0 = data_102a6958;
    data_1054d1b4 = 0x8004efu;
}

extern "C" bool fn_032bb5f0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_032bb634(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032bb640(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032bb64c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032bb658(void* p) { return false; }

extern "C" bool fn_032bb660(void* p) { return false; }

extern "C" bool fn_032bb670(void* p) { return false; }

extern "C" bool fn_032bb678(void* p) { return false; }

extern "C" bool fn_032bb680(void* p) { return true; }

extern "C" void* fn_032bb68c(void*, void*) { return 0; }

extern "C" int fn_032bb694(const void*) { return 0; }

extern "C" bool fn_032bb69c(void* p) { return true; }

extern "C" void* fn_032bb6a4(const void*) { return 0; }

extern "C" bool fn_032bb6ac(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032bb6c0(void*) {}

extern "C" void* fn_032bb6c4(const void*, unsigned int) { return 0; }

extern "C" bool fn_032bba10(void*, const void*) { return true; }
