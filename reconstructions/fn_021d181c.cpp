#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104880e0, data_104880e4, data_10046164,
                            Pointer, data_104880d8, data_104880dc, data_10046154,
                            Pointer, data_10485ed4, data_10486d3c, data_10046144,
                            Pointer, data_10485ed0, data_10486d38, data_10046134);

extern "C" bool fn_021d181c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
