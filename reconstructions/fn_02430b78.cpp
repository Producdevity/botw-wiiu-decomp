#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104892fc, data_104892f8, data_100b3dc8,
                            Pointer, data_10489210, data_1048920c, data_100b3db8,
                            Pointer, data_10487130, data_10487158, data_100b3da8,
                            Token, data_10485ed4, data_10486d3c, data_100b3d98,
                            Token, data_10485ed0, data_10486d38, data_100b3d88);

extern "C" bool fn_02430b78(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
