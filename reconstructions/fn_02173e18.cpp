#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488070, data_10488074, data_10035ad4,
                            Pointer, data_10487eb8, data_10487ebc, data_10035ac4,
                            Pointer, data_10485ed4, data_10486d3c, data_10035ab4,
                            Pointer, data_10485ed0, data_10486d38, data_10035aa4);

extern "C" bool fn_02173e18(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
