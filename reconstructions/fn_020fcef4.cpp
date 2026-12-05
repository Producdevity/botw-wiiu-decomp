#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10487814, data_10487818, data_100205ec,
                            Pointer, data_1048780c, data_10487810, data_100205dc,
                            Pointer, data_10487130, data_10487158, data_100205a4,
                            Token, data_10485ed4, data_10486d3c, data_10020594,
                            Token, data_10485ed0, data_10486d38, data_10020584);

extern "C" bool fn_020fcef4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
