#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104892d0, data_104892d4, data_100808d8,
                            Pointer, data_10489128, data_1048912c, data_100808c8,
                            Pointer, data_10487130, data_10487158, data_100808b8,
                            Token, data_10485ed4, data_10486d3c, data_100808a8,
                            Token, data_10485ed0, data_10486d38, data_10080898);

extern "C" bool fn_02309378(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
