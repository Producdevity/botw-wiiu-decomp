#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048dba8, data_1048dbac, data_1015b558,
                            Pointer, data_1048b7c0, data_1048b7c4, data_1015b548,
                            Pointer, data_1048b520, data_1048b524, data_1015b538,
                            Token, data_10485ed8, data_10486e88, data_1015b528,
                            Token, data_10485ed0, data_10486d38, data_1015b518);

extern "C" bool fn_028e567c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
