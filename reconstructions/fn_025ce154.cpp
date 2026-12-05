#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048bd8c, data_1048bd90, data_100ee3d8,
                            Pointer, data_1048bd84, data_1048bd88, data_100ee3b8,
                            Pointer, data_10485ed8, data_10486e88, data_100ee3a8,
                            Pointer, data_10485ed0, data_10486d38, data_100ee398);

extern "C" bool fn_025ce154(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
