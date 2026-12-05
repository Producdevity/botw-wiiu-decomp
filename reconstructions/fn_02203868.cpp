#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488aa4, data_10488aa8, data_100522bc,
                            Pointer, data_10487c80, data_10487c84, data_100522ac,
                            Pointer, data_10485ed4, data_10486d3c, data_1005229c,
                            Pointer, data_10485ed0, data_10486d38, data_1005228c);

extern "C" bool fn_02203868(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
