#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b508, data_1048b50c, data_1014a670,
                            Pointer, data_104892c8, data_1048b1fc, data_1014a630,
                            Pointer, data_10485ed8, data_10486e88, data_1014a620,
                            Pointer, data_10485ed0, data_10486d38, data_1014a610);

extern "C" bool fn_02871704(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
