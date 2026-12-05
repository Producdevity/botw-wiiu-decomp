#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048b458, data_1048b45c, data_100cecb8,
                            Pointer, data_1048b438, data_1048b43c, data_100cec78,
                            Pointer, data_104892c8, data_1048b1fc, data_100cec18,
                            Token, data_10485ed8, data_10486e88, data_100cec08,
                            Token, data_10485ed0, data_10486d38, data_100ceb90);

extern "C" bool fn_024f59ec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
