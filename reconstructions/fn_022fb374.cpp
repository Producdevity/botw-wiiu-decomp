#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489af0, data_10489aec, data_1007d114,
                            Pointer, data_10487558, data_1048755c, data_1007d104,
                            Pointer, data_10485ed4, data_10486d3c, data_1007d0f4,
                            Pointer, data_10485ed0, data_10486d38, data_1007d0e4);

extern "C" bool fn_022fb374(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
