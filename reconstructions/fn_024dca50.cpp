#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b2f0, data_1048b2ec, data_100cae70,
                            Pointer, data_1048b2a0, data_1048b29c, data_100cae60,
                            Pointer, data_10485ed8, data_10486e88, data_100cae50,
                            Pointer, data_10485ed0, data_10486d38, data_100cae40);

extern "C" bool fn_024dca50(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
