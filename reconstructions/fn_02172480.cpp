#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488060, data_10488064, data_100356ec,
                            Pointer, data_10487f8c, data_10487f90, data_100356dc,
                            Pointer, data_10485ed4, data_10486d3c, data_100356cc,
                            Pointer, data_10485ed0, data_10486d38, data_100356bc);

extern "C" bool fn_02172480(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
