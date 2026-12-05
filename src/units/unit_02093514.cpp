#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02093054(void* p) { return (*(unsigned char*)((char*)p + 4) >> 1) & 1; }

extern "C" int fn_02093060(void* object) { return (*(unsigned char*)((char*)object + 4)) & 1; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02093118(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0209316c(void* p) { return true; }

extern "C" unsigned data_1049cd24;

extern "C" float data_1049cd28;

extern "C" float data_1049cd2c;

extern "C" unsigned data_1049cd30;

extern "C" const float data_10012714;

extern "C" const float data_10012718;

extern "C" void fn_02093514() {
    data_1049cd24 = 0;
    data_1049cd28 = data_10012714;
    data_1049cd2c = data_10012718;
    data_1049cd30 = 0x8004efu;
}

extern "C" bool fn_02093554(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02093598(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_020935dc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020935e8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020935f4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02093600(void* p) { return false; }

extern "C" bool fn_02093608(void* p) { return false; }

extern "C" bool fn_02093610(void* p) { return true; }

extern "C" bool fn_02093618(void* p) { return false; }

extern "C" bool fn_02093620(void* p) { return false; }

extern "C" bool fn_02093628(void* p) { return true; }

extern "C" void* fn_02093634(void*, void*) { return 0; }

extern "C" int fn_0209363c(const void*) { return 0; }

extern "C" bool fn_02093644(void* p) { return true; }

extern "C" void* fn_0209364c(const void*) { return 0; }

extern "C" bool fn_02093654(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02093668(void*) {}

extern "C" void* fn_0209366c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02093994(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104871c0, data_104871c4, data_100126dc, Token,
                            data_10485ed4, data_10486d3c, data_100126cc, Token, data_10485ed0,
                            data_10486d38, data_100126bc);

extern "C" bool fn_0209399c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
