#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048dab0, data_1048dab4, data_1015470c,
                            Pointer, data_1048daa8, data_1048daac, data_101546fc,
                            Pointer, data_1048daa0, data_1048daa4, data_1015469c,
                            Token, data_10485ed8, data_10486e88, data_1015468c,
                            Token, data_10485ed0, data_10486d38, data_1015467c);

extern "C" bool fn_028aa1ec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
