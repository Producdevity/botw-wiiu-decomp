#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN8(Chain,
                            Token, data_10489654, data_10489650, data_100715ec,
                            Token, data_1048964c, data_10489648, data_100715dc,
                            Token, data_104877bc, data_104877c0, data_100715cc,
                            Token, data_1048739c, data_104873a0, data_100715bc,
                            Token, data_10487388, data_10487384, data_100715ac,
                            Token, data_10487130, data_10487158, data_1007159c,
                            Pointer, data_10485ed4, data_10486d3c, data_1007158c,
                            Token, data_10485ed0, data_10486d38, data_1007157c);

extern "C" bool fn_022a653c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
