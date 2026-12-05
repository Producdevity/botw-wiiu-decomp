#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10487528, data_1048752c, data_100754cc,
                            Pointer, data_10487520, data_10487524, data_100754bc,
                            Pointer, data_10487130, data_10487158, data_100754ac,
                            Token, data_10485ed4, data_10486d3c, data_1007549c,
                            Token, data_10485ed0, data_10486d38, data_1007548c);

extern "C" bool fn_022c5518(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
