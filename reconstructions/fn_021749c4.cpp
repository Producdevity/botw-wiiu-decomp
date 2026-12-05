#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488078, data_1048807c, data_10035c4c,
                            Pointer, data_10487eb8, data_10487ebc, data_10035c3c,
                            Pointer, data_10485ed4, data_10486d3c, data_10035c2c,
                            Pointer, data_10485ed0, data_10486d38, data_10035c1c);

extern "C" bool fn_021749c4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
