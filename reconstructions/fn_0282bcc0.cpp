#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d418, data_1048d41c, data_10140074,
                            Pointer, data_1048b1b4, data_1048b1b8, data_10140064,
                            Pointer, data_10485ed8, data_10486e88, data_10140054,
                            Pointer, data_10485ed0, data_10486d38, data_10140044);

extern "C" bool fn_0282bcc0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
