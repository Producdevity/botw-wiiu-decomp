#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489dd8, data_10489ddc, data_10085548,
                            Token, data_10485ed4, data_10486d3c, data_10085538,
                            Token, data_10485ed0, data_10486d38, data_10085528);

extern "C" bool fn_0231ee40(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
