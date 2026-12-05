#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487944, data_10487948, data_10023e9c,
                            Pointer, data_1048793c, data_10487940, data_10023e8c,
                            Pointer, data_10485ed4, data_10486d3c, data_10023e7c,
                            Pointer, data_10485ed0, data_10486d38, data_10023e6c);

extern "C" bool fn_0210f308(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
