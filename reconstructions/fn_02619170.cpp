#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048bfcc, data_1048bfd0, data_100f7c74,
                            Pointer, data_1048bfac, data_1048bfb0, data_100f7c64,
                            Pointer, data_10485ed8, data_10486e88, data_100f7c54,
                            Pointer, data_10485ed0, data_10486d38, data_100f7c44);

extern "C" bool fn_02619170(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
