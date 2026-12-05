#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN8(Chain,
                            Token, data_1048a880, data_1048a884, data_100a7768,
                            Token, data_1048a878, data_1048a87c, data_100a7758,
                            Token, data_1048a868, data_1048a86c, data_100a7748,
                            Token, data_10487528, data_1048752c, data_100a7738,
                            Token, data_10487520, data_10487524, data_100a7728,
                            Token, data_10487130, data_10487158, data_100a7718,
                            Pointer, data_10485ed4, data_10486d3c, data_100a7708,
                            Token, data_10485ed0, data_10486d38, data_100a76f8);

extern "C" bool fn_023ec6e8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
