#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048dbe0, data_1048dbe4, data_1015c26c,
                            Pointer, data_1048bf8c, data_1048bf90, data_1015c25c,
                            Pointer, data_1048b260, data_1048b25c, data_1015c24c,
                            Token, data_10485ed8, data_10486e88, data_1015c23c,
                            Token, data_10485ed0, data_10486d38, data_1015c21c);

extern "C" bool fn_028ea55c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
