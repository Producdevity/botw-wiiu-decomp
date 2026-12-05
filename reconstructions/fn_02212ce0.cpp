#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488c18, data_10488c1c, data_10055be0,
                            Pointer, data_10487c80, data_10487c84, data_10055bd0,
                            Pointer, data_10485ed4, data_10486d3c, data_10055bc0,
                            Pointer, data_10485ed0, data_10486d38, data_10055bb0);

extern "C" bool fn_02212ce0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
