#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048c44c, data_1048c450, data_10107d18,
                            Pointer, data_1048c444, data_1048c448, data_10107d08,
                            Pointer, data_1048b288, data_1048b284, data_10107cf8,
                            Token, data_10485ed8, data_10486e88, data_10107ce8,
                            Token, data_10485ed0, data_10486d38, data_10107cd8);

extern "C" bool fn_0267cbb0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
