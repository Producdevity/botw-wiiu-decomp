#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a200, data_1048a204, data_1009200c,
                            Pointer, data_1048a1f0, data_1048a1f4, data_10091ffc,
                            Pointer, data_10485ed4, data_10486d3c, data_10091fdc,
                            Pointer, data_10485ed0, data_10486d38, data_10091fcc);

extern "C" bool fn_02371468(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
