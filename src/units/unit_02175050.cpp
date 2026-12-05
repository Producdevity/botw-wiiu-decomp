#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02175efc(void* object, unsigned flags);

extern "C" void fn_02174b4c(void* object, unsigned flags) {
    teardown::destroy<fn_02175efc, 0, 0>(object, flags);
}

extern "C" unsigned data_104a5484;

extern "C" float data_104a5488;

extern "C" float data_104a548c;

extern "C" unsigned data_104a5490;

extern "C" const float data_10035e98;

extern "C" const float data_10035e9c;

extern "C" void fn_02175050() {
    data_104a5484 = 0;
    data_104a5488 = data_10035e98;
    data_104a548c = data_10035e9c;
    data_104a5490 = 0x8004efu;
}

extern "C" bool fn_02175090(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_021750d4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021750e0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021750ec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021750f8(void* p) { return false; }

extern "C" bool fn_02175100(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488080, data_10488084, data_10035e50, Pointer,
                            data_10487eb8, data_10487ebc, data_10035e40, Pointer, data_10485ed4,
                            data_10486d3c, data_10035e30, Pointer, data_10485ed0, data_10486d38,
                            data_10035e20);

extern "C" bool fn_02175304(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
