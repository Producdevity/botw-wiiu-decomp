#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048714c, data_10487150, data_1001160c,
                            Pointer, data_10487144, data_10487148, data_100115fc,
                            Pointer, data_10485ed4, data_10486d3c, data_100115ec,
                            Pointer, data_10485ed0, data_10486d38, data_100115dc);

extern "C" bool fn_020901d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
