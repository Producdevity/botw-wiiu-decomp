#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488058, data_1048805c, data_10035584,
                            Pointer, data_10487eb8, data_10487ebc, data_10035574,
                            Pointer, data_10485ed4, data_10486d3c, data_10035564,
                            Pointer, data_10485ed0, data_10486d38, data_10035554);

extern "C" bool fn_02171ebc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
