#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048c664, data_1048c668, data_10112210,
                            Pointer, data_1048c65c, data_1048c660, data_10112200,
                            Pointer, data_1048b288, data_1048b284, data_101121f0,
                            Token, data_10485ed8, data_10486e88, data_101121e0,
                            Token, data_10485ed0, data_10486d38, data_101121d0);

extern "C" bool fn_026c8b74(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
