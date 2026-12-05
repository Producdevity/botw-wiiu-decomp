#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488c20, data_10488c24, data_10055d28,
                            Pointer, data_10487c80, data_10487c84, data_10055d18,
                            Pointer, data_10485ed4, data_10486d3c, data_10055d08,
                            Pointer, data_10485ed0, data_10486d38, data_10055cf8);

extern "C" bool fn_02213180(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
