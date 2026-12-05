#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048beac, data_1048beb0, data_100f3c54,
                            Pointer, data_1048bea4, data_1048bea8, data_100f3c44,
                            Pointer, data_10485ed8, data_10486e88, data_100f3c34,
                            Pointer, data_10485ed0, data_10486d38, data_100f3c24);

extern "C" bool fn_025fcd70(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
