#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048f114, data_10494238, data_102e0fc0,
                            Pointer, data_1048f110, data_104941d8, data_102e0fb0,
                            Pointer, data_10486c80, data_104912b4, data_102e0fa0,
                            Pointer, data_10486c7c, data_104912b0, data_102e0f90);

extern "C" bool fn_03551ee0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
