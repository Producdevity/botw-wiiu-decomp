#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048bfec, data_1048bff0, data_100f867c,
                            Pointer, data_1048b288, data_1048b284, data_100f865c,
                            Pointer, data_10485ed8, data_10486e88, data_100f864c,
                            Pointer, data_10485ed0, data_10486d38, data_100f863c);

extern "C" bool fn_0261da5c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
