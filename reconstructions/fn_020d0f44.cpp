#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487560, data_10487564, data_10019860,
                            Pointer, data_10487558, data_1048755c, data_10019850,
                            Pointer, data_10485ed4, data_10486d3c, data_10019840,
                            Pointer, data_10485ed0, data_10486d38, data_10019830);

extern "C" bool fn_020d0f44(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
