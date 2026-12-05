#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ae74, data_1048ae78, data_100b8668,
                            Pointer, data_10487160, data_1048715c, data_100b8658,
                            Pointer, data_10487130, data_10487158, data_100b8648,
                            Token, data_10485ed4, data_10486d3c, data_100b8638,
                            Token, data_10485ed0, data_10486d38, data_100b8628);

extern "C" bool fn_0244bdc4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
