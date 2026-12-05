#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489978, data_10489974, data_10079a50,
                            Pointer, data_10489210, data_1048920c, data_10079a40,
                            Pointer, data_10487130, data_10487158, data_10079a30,
                            Token, data_10485ed4, data_10486d3c, data_10079a20,
                            Token, data_10485ed0, data_10486d38, data_10079a10);

extern "C" bool fn_022e5890(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
