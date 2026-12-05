#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489430, data_10489434, data_1006c0b8,
                            Pointer, data_10487478, data_1048747c, data_1006c0a8,
                            Pointer, data_10485ed4, data_10486d3c, data_1006c098,
                            Pointer, data_10485ed0, data_10486d38, data_1006c088);

extern "C" bool fn_02281c34(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
