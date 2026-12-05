#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048dc74, data_1048dc78, data_1015e848,
                            Pointer, data_104892c8, data_1048b1fc, data_1015e838,
                            Pointer, data_10485ed8, data_10486e88, data_1015e828,
                            Pointer, data_10485ed0, data_10486d38, data_1015e818);

extern "C" bool fn_028fbe50(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
