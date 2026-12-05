#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN8(Chain,
                            Token, data_10489160, data_10489164, data_100652bc,
                            Token, data_10489158, data_1048915c, data_100652ac,
                            Token, data_10489118, data_1048911c, data_1006529c,
                            Token, data_1048739c, data_104873a0, data_1006528c,
                            Token, data_10487388, data_10487384, data_1006527c,
                            Token, data_10487130, data_10487158, data_1006526c,
                            Pointer, data_10485ed4, data_10486d3c, data_1006525c,
                            Token, data_10485ed0, data_10486d38, data_1006524c);

extern "C" bool fn_0225f738(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
