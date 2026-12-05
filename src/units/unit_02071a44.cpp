#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020714f8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0207169c(void*) { return true; }

extern "C" unsigned data_1049b430;

extern "C" float data_1049b434;

extern "C" float data_1049b438;

extern "C" unsigned data_1049b43c;

extern "C" const float data_1000c100;

extern "C" const float data_1000c104;

extern "C" void fn_02071a44() {
    data_1049b430 = 0;
    data_1049b434 = data_1000c100;
    data_1049b438 = data_1000c104;
    data_1049b43c = 0x8004efu;
}

extern "C" bool fn_02071a84(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02071ac8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02071ad4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02071ae0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02071aec(void*) { return false; }

extern "C" bool fn_02071af4(void*) { return false; }

extern "C" bool fn_02071b04(void*) { return false; }

extern "C" bool fn_02071b0c(void*) { return false; }

extern "C" bool fn_02071b14(void*) { return true; }

extern "C" void* fn_02071b20(void*, void*) { return 0; }

extern "C" int fn_02071b28(const void*) { return 0; }

extern "C" bool fn_02071b30(void*) { return true; }

extern "C" void* fn_02071b38(const void*) { return 0; }

extern "C" bool fn_02071b40(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02071b54(void*) {}

extern "C" void* fn_02071b58(const void*, unsigned int) { return 0; }

extern "C" bool fn_02071ea4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486e68, data_10486e6c, data_1000c0b4, Token,
                            data_10485ed4, data_10486d3c, data_1000c0a4, Token, data_10485ed0,
                            data_10486d38, data_1000c094);

extern "C" bool fn_02071eac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
