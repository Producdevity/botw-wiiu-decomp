#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048995c, data_10489960, data_10079730,
                            Pointer, data_1048994c, data_10489950, data_10079720,
                            Pointer, data_10485ed4, data_10486d3c, data_10079710,
                            Pointer, data_10485ed0, data_10486d38, data_10079700);

extern "C" bool fn_022e4638(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
