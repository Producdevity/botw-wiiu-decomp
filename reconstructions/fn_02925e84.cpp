#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048dee4, data_1048dee8, data_1016710c,
                            Pointer, data_1048cf60, data_1048cf5c, data_101670fc,
                            Pointer, data_10485ed8, data_10486e88, data_101670ec,
                            Pointer, data_10485ed0, data_10486d38, data_101670dc);

extern "C" bool fn_02925e84(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
