#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104886d4, data_104886d8, data_10048650,
                            Pointer, data_10488680, data_1048867c, data_10048640,
                            Pointer, data_10485ed4, data_10486d3c, data_10048630,
                            Pointer, data_10485ed0, data_10486d38, data_10048620);

extern "C" bool fn_021d9af4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
