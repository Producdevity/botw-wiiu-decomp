#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487fa0, data_10487f9c, data_10034088,
                            Pointer, data_10486d58, data_10486d54, data_10034078,
                            Pointer, data_10485ed4, data_10486d3c, data_10034048,
                            Pointer, data_10485ed0, data_10486d38, data_10034038);

extern "C" bool fn_0216ae88(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
