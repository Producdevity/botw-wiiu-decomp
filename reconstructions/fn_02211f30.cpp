#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488c00, data_10488c04, data_10055770,
                            Pointer, data_10488bf8, data_10488bfc, data_10055760,
                            Pointer, data_10485ed4, data_10486d3c, data_10055740,
                            Pointer, data_10485ed0, data_10486d38, data_10055730);

extern "C" bool fn_02211f30(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
