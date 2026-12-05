#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488244, data_10488248, data_1029aa0c,
                            Pointer, data_104879f8, data_104879fc, data_1029a9fc,
                            Pointer, data_10485ed4, data_10486d3c, data_1029a9dc,
                            Pointer, data_10485ed0, data_10486d38, data_1029a9cc);

extern "C" bool fn_03268830(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
