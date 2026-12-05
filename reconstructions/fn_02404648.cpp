#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048a9f0, data_1048a9f4, data_100ab058,
                            Pointer, data_1048982c, data_10489830, data_100ab048,
                            Pointer, data_10489824, data_10489828, data_100ab038,
                            Token, data_10485ed4, data_10486d3c, data_100ab028,
                            Token, data_10485ed0, data_10486d38, data_100ab018);

extern "C" bool fn_02404648(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
