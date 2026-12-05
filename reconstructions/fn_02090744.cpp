#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10487168, data_10487164, data_10011788,
                            Pointer, data_10487160, data_1048715c, data_10011778,
                            Pointer, data_10487130, data_10487158, data_10011768,
                            Token, data_10485ed4, data_10486d3c, data_10011758,
                            Token, data_10485ed0, data_10486d38, data_10011748);

extern "C" bool fn_02090744(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
