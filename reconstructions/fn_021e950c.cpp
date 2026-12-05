#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488860, data_1048885c, data_1004c778,
                            Pointer, data_10488854, data_10488858, data_1004c768,
                            Pointer, data_10485ed4, data_10486d3c, data_1004c758,
                            Pointer, data_10485ed0, data_10486d38, data_1004c748);

extern "C" bool fn_021e950c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
