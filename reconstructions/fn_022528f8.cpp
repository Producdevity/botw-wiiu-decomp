#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489050, data_10489054, data_100621cc,
                            Pointer, data_10489048, data_1048904c, data_100621bc,
                            Pointer, data_10485ed4, data_10486d3c, data_100621ac,
                            Pointer, data_10485ed0, data_10486d38, data_1006219c);

extern "C" bool fn_022528f8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
