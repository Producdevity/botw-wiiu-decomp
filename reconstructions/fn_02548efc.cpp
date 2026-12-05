#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b864, data_1048b860, data_100dba34,
                            Pointer, data_1048b85c, data_1048b858, data_100dba24,
                            Pointer, data_10485ed8, data_10486e88, data_100dba14,
                            Pointer, data_10485ed0, data_10486d38, data_100dba04);

extern "C" bool fn_02548efc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
