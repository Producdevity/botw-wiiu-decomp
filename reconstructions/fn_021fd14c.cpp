#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488a3c, data_10488a40, data_10050adc,
                            Pointer, data_10488a34, data_10488a38, data_10050acc,
                            Pointer, data_10485ed4, data_10486d3c, data_10050abc,
                            Pointer, data_10485ed0, data_10486d38, data_10050aac);

extern "C" bool fn_021fd14c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
