#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048dac8, data_1048dacc, data_10154c18,
                            Pointer, data_1048dac0, data_1048dac4, data_10154c08,
                            Pointer, data_10488fc8, data_1048c144, data_10154bf8,
                            Token, data_10485ed8, data_10486e88, data_10154be8,
                            Token, data_10485ed0, data_10486d38, data_10154bd8);

extern "C" bool fn_028abd84(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
