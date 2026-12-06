#include "botw/runtime_type_chain.h"

extern "C" bool fn_0329ddb8(void* p) { return false; }

extern "C" bool fn_0329ddc0(void* p) { return false; }

extern "C" bool fn_0329ddcc(void* p) { return true; }

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" s32 data_102a3140;

namespace {
struct ValueTablePair {
    s32* table;
    s32 value;
};
} // namespace

extern "C" void fn_0329ddd8(void* storage) {
    ValueTablePair* object = static_cast<ValueTablePair*>(storage);

    if (object != 0 || (object = static_cast<ValueTablePair*>(fn_0308e578(8U)), object != 0)) {
        object->value = 0;
        object->table = &data_102a3140;
    }
}

extern "C" unsigned char data_10549fec[];

extern "C" void* fn_032a0b50() { return data_10549fec; }

extern "C" void* fn_032a0b5c() { return data_10549fec; }

extern "C" void* fn_032a0d84(void* p) { return (char*)p + 28; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486554, data_10492c5c, data_102a2fd8, Token,
                            data_10486550, data_104927ec, data_102a2fc8, Token, data_10486548,
                            data_104927e4, data_102a2fa8);

extern "C" bool fn_032a0dc0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
