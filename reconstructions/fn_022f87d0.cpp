#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489ae4, data_10489ae8, data_1007cb38,
                            Pointer, data_10489adc, data_10489ae0, data_1007cb28,
                            Pointer, data_10485ed4, data_10486d3c, data_1007cb18,
                            Pointer, data_10485ed0, data_10486d38, data_1007cb08);

extern "C" bool fn_022f87d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
