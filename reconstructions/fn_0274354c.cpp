#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048caec, data_1048caf0, data_10122330,
                            Pointer, data_1048b5e0, data_1048b5e4, data_10122320,
                            Pointer, data_10485ed8, data_10486e88, data_10122310,
                            Pointer, data_10485ed0, data_10486d38, data_10122300);

extern "C" bool fn_0274354c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
