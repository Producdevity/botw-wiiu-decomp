#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN8(Chain,
                            Token, data_1048932c, data_10489328, data_10069568,
                            Token, data_1048796c, data_10487970, data_10069558,
                            Token, data_10487964, data_10487968, data_10069548,
                            Token, data_1048795c, data_10487960, data_10069538,
                            Token, data_10487388, data_10487384, data_10069528,
                            Token, data_10487130, data_10487158, data_10069518,
                            Pointer, data_10485ed4, data_10486d3c, data_10069508,
                            Token, data_10485ed0, data_10486d38, data_100694f8);

extern "C" bool fn_02274100(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
