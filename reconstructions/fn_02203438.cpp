#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488a98, data_10488a94, data_100520cc,
                            Pointer, data_10487c80, data_10487c84, data_100520bc,
                            Pointer, data_10485ed4, data_10486d3c, data_100520ac,
                            Pointer, data_10485ed0, data_10486d38, data_1005209c);

extern "C" bool fn_02203438(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
