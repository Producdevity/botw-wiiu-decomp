#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104886c4, data_104886c8, data_100482cc,
                            Pointer, data_10488680, data_1048867c, data_100482bc,
                            Pointer, data_10485ed4, data_10486d3c, data_100482ac,
                            Pointer, data_10485ed0, data_10486d38, data_1004829c);

extern "C" bool fn_021d8f7c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
