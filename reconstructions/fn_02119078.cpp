#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487a28, data_10487a2c, data_10025fec,
                            Pointer, data_10487130, data_10487158, data_10025fdc,
                            Pointer, data_10485ed4, data_10486d3c, data_10025fcc,
                            Pointer, data_10485ed0, data_10486d38, data_10025fbc);

extern "C" bool fn_02119078(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
