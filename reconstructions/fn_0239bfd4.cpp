#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN8(Chain,
                            Token, data_1048a444, data_1048a448, data_10099178,
                            Token, data_1048a43c, data_1048a440, data_10099168,
                            Token, data_104877bc, data_104877c0, data_10099148,
                            Token, data_1048739c, data_104873a0, data_10099138,
                            Token, data_10487388, data_10487384, data_10099128,
                            Token, data_10487130, data_10487158, data_10099118,
                            Pointer, data_10485ed4, data_10486d3c, data_10099108,
                            Token, data_10485ed0, data_10486d38, data_100990f8);

extern "C" bool fn_0239bfd4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
