#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022fc7a8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_022fc7fc(void* p) { return true; }

extern "C" unsigned fn_022fcd5c(void* p) { return *(unsigned*)(*(char**)((char*)p + 0) + 244); }

extern "C" unsigned data_104b617c;

extern "C" float data_104b6180;

extern "C" float data_104b6184;

extern "C" unsigned data_104b6188;

extern "C" const float data_1007d5a8;

extern "C" const float data_1007d5ac;

extern "C" void fn_022fcd68() {
    data_104b617c = 0;
    data_104b6180 = data_1007d5a8;
    data_104b6184 = data_1007d5ac;
    data_104b6188 = 0x8004efu;
}

extern "C" bool fn_022fcda8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_022fcdec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022fcdf8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022fce04(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022fce10(void* p) { return false; }

extern "C" bool fn_022fce18(void* p) { return false; }

extern "C" bool fn_022fce20(void* p) { return true; }

extern "C" bool fn_022fce28(void* p) { return false; }

extern "C" bool fn_022fce30(void* p) { return false; }

extern "C" bool fn_022fce38(void* p) { return true; }

extern "C" void* fn_022fce44(void*, void*) { return 0; }

extern "C" int fn_022fce4c(const void*) { return 0; }

extern "C" bool fn_022fce54(void* p) { return true; }

extern "C" void* fn_022fce5c(const void*) { return 0; }

extern "C" bool fn_022fce64(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022fce78(void*) {}

extern "C" void* fn_022fce7c(const void*, unsigned int) { return 0; }

extern "C" bool fn_022fd014(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489adc, data_10489ae0, data_1007d56c, Token,
                            data_10485ed4, data_10486d3c, data_1007d55c, Token, data_10485ed0,
                            data_10486d38, data_1007d54c);

extern "C" bool fn_022fd01c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
