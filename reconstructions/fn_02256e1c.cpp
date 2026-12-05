#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048909c, data_10489098, data_10062f1c,
                            Pointer, data_1048908c, data_10489088, data_10062f0c,
                            Pointer, data_10485ed4, data_10486d3c, data_10062efc,
                            Pointer, data_10485ed0, data_10486d38, data_10062eec);

extern "C" bool fn_02256e1c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
