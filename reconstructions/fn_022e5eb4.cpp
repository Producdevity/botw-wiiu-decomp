#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048998c, data_10489990, data_10079d58,
                            Pointer, data_10489984, data_10489988, data_10079d48,
                            Pointer, data_10485ed4, data_10486d3c, data_10079d38,
                            Pointer, data_10485ed0, data_10486d38, data_10079d28);

extern "C" bool fn_022e5eb4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
