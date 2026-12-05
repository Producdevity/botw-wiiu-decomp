#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fd40, data_1049291c, data_1029ab94,
                            Pointer, data_104879f8, data_104879fc, data_1029ab84,
                            Pointer, data_10485ed4, data_10486d3c, data_1029ab64,
                            Pointer, data_10485ed0, data_10486d38, data_1029ab54);

extern "C" bool fn_03268ed4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
