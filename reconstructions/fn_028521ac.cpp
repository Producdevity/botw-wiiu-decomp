#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b250, data_1048b24c, data_101464b8,
                            Pointer, data_1048b248, data_1048b244, data_101464a8,
                            Pointer, data_10485ed8, data_10486e88, data_10146498,
                            Pointer, data_10485ed0, data_10486d38, data_10146488);

extern "C" bool fn_028521ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
