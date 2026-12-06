#include "botw/runtime_type_chain.h"

extern "C" unsigned char fn_03860c54(void* p) { return *((unsigned char*)p + 4); }

namespace {
struct ClampedShortSource {
    unsigned char unknown_0[6];
    short value;
};
} // namespace

extern "C" short fn_03862700(void* object) {
    short value = static_cast<ClampedShortSource*>(object)->value;
    if (value >= 0) {
        return value;
    }
    return 1;
}

extern "C" unsigned data_10580dcc;

extern "C" float data_10580dd0;

extern "C" float data_10580dd4;

extern "C" unsigned data_10580dd8;

extern "C" const float data_10328348;

extern "C" const float data_1032834c;

extern "C" void fn_03862718() {
    data_10580dcc = 0;
    data_10580dd0 = data_10328348;
    data_10580dd4 = data_1032834c;
    data_10580dd8 = 0x8004efu;
}

extern "C" bool fn_0386275c(void* p) { return true; }

extern "C" bool fn_03862778(void* p) { return true; }

extern "C" int fn_03862788(void* p) { return -1; }

extern "C" int fn_03862790(void* p) { return -1; }

extern "C" bool fn_03862798(void* p) { return false; }

extern "C" bool fn_038627a0(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104873e8, data_10495dc8, data_103282e0, Token,
                            data_104873e4, data_10495dc4, data_103282d0, Token, data_10486300,
                            data_10495dac, data_103282c0);

extern "C" bool fn_038627ac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
