#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048b440, data_1048b444, data_100ce448,
                            Pointer, data_1048b438, data_1048b43c, data_100ce438,
                            Pointer, data_104892c8, data_1048b1fc, data_100ce400,
                            Token, data_10485ed8, data_10486e88, data_100ce3f0,
                            Token, data_10485ed0, data_10486d38, data_100ce3e0);

extern "C" bool fn_024f17e4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
