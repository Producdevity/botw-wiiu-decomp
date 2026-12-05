#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048901c, data_10489020, data_100619f8,
                            Pointer, data_10489014, data_10489018, data_100619e8,
                            Pointer, data_1048900c, data_10489010, data_100619d8,
                            Token, data_10485ed4, data_10486d3c, data_100619c8,
                            Token, data_10485ed0, data_10486d38, data_100619b8);

extern "C" bool fn_02250014(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
