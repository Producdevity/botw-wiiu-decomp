#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022ac864(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_022ac8b8(void*, void*) { return true; }

extern "C" float data_10072770;

extern "C" void fn_022ac8c0(void* object) { *(float*)((char*)object + 24) = data_10072770; }

extern "C" void fn_022ac960(void*) {}

extern "C" unsigned data_104b369c;

extern "C" float data_104b36a0;

extern "C" float data_104b36a4;

extern "C" unsigned data_104b36a8;

extern "C" const float data_10072794;

extern "C" const float data_10072798;

extern "C" void fn_022acae8() {
    data_104b369c = 0;
    data_104b36a0 = data_10072794;
    data_104b36a4 = data_10072798;
    data_104b36a8 = 0x8004efu;
}

extern "C" bool fn_022acb28(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_022acb6c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022acb78(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022acb84(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022acb90(void*) { return false; }

extern "C" bool fn_022acb98(void*) { return false; }

extern "C" bool fn_022acba0(void* p) { return true; }

extern "C" bool fn_022acba8(void* p) { return false; }

extern "C" bool fn_022acbb0(void* p) { return false; }

extern "C" bool fn_022acbb8(void*) { return true; }

extern "C" void fn_022acbc0(void*) {}

extern "C" void* fn_022acbc4(void*, void*) { return 0; }

extern "C" int fn_022acbcc(const void*) { return 0; }

extern "C" bool fn_022acbd4(void*, void*, void*) { return true; }

extern "C" void* fn_022acbdc(const void*) { return 0; }

extern "C" bool fn_022acbe4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022acbf8(void*) {}

extern "C" void* fn_022acbfc(const void*, unsigned int) { return 0; }

extern "C" bool fn_022acd94(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104896c0, data_104896c4, data_10072760, Token,
                            data_10485ed4, data_10486d3c, data_10072750, Token, data_10485ed0,
                            data_10486d38, data_10072740);

extern "C" bool fn_022acd9c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
