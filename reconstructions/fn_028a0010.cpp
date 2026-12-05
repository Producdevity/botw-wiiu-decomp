#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048da30, data_1048da34, data_10152790,
                            Pointer, data_1048c64c, data_1048c650, data_10152780,
                            Pointer, data_1048b5e0, data_1048b5e4, data_10152760,
                            Token, data_10485ed8, data_10486e88, data_10152750,
                            Token, data_10485ed0, data_10486d38, data_10152740);

extern "C" bool fn_028a0010(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
