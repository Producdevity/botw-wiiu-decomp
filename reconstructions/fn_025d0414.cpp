#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048bdb4, data_1048bdb8, data_100eea80,
                            Pointer, data_1048bdac, data_1048bdb0, data_100eea70,
                            Pointer, data_1048bda4, data_1048bda8, data_100eea60,
                            Token, data_10485ed8, data_10486e88, data_100eea50,
                            Token, data_10485ed0, data_10486d38, data_100eea40);

extern "C" bool fn_025d0414(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
