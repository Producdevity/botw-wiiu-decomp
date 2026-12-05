#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fcf0, data_10492ccc, data_102a7000,
                            Pointer, data_104881d4, data_104881d0, data_102a6ff0,
                            Pointer, data_10485ed4, data_10486d3c, data_102a6fe0,
                            Pointer, data_10485ed0, data_10486d38, data_102a6fd0);

extern "C" bool fn_032c041c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
