#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488b88, data_10488b8c, data_100547b0,
                            Pointer, data_10487c80, data_10487c84, data_100547a0,
                            Pointer, data_10485ed4, data_10486d3c, data_10054790,
                            Pointer, data_10485ed0, data_10486d38, data_10054780);

extern "C" bool fn_0220e064(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
