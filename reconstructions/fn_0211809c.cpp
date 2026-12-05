#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487a00, data_10487a04, data_100259c8,
                            Pointer, data_104879f8, data_104879fc, data_100259b8,
                            Pointer, data_10485ed4, data_10486d3c, data_10025998,
                            Pointer, data_10485ed0, data_10486d38, data_10025988);

extern "C" bool fn_0211809c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
