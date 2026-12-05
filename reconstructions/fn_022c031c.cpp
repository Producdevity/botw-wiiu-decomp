#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487764, data_10487760, data_10074588,
                            Pointer, data_1048775c, data_10487758, data_10074578,
                            Pointer, data_10485ed4, data_10486d3c, data_10074568,
                            Pointer, data_10485ed0, data_10486d38, data_10074558);

extern "C" bool fn_022c031c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
