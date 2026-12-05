#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"
#include "botw/sentinel_record.h"
#include "botw/vtable_construction.h"

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10024ce8[];

extern "C" void* fn_02113968(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0379468c, 16, data_10024ce8>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021139cc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02113a50(void*, void*) { return true; }

extern "C" unsigned data_1049f808;

extern "C" float data_1049f80c;

extern "C" float data_1049f810;

extern "C" unsigned data_1049f814;

extern "C" const float data_10024ce0;

extern "C" const float data_10024ce4;

extern "C" void fn_02113a5c() {
    sentinel_record::initialize<&data_1049f808, &data_1049f80c, &data_1049f810, &data_1049f814,
                                &data_10024ce0, &data_10024ce4>();
}

extern "C" bool fn_02113a9c(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_02113aa8(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_02113ab4(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_02113ac0(void*) { return false; }

extern "C" bool fn_02113ac8(void*) { return false; }

extern "C" void fn_02113ad4(void*) {}

extern "C" bool fn_02113ad8(void* p) { return false; }

extern "C" bool fn_02113ae0(void* p) { return false; }

extern "C" bool fn_02113ae8(void*) { return true; }

extern "C" void fn_02113af0(void*) {}

extern "C" void* fn_02113af4(void*, void*) { return 0; }

extern "C" int fn_02113afc(const void*) { return 0; }

extern "C" bool fn_02113b04(void*, void*, void*) { return true; }

extern "C" void* fn_02113b0c(const void*) { return 0; }

extern "C" bool fn_02113b14(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_02113b28(void*) {}

extern "C" void* fn_02113b2c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02113b38(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104879a0, data_104879a4, data_10024cd0, Token,
                            data_10485ed4, data_10486d3c, data_10024cc0, Token, data_10485ed0,
                            data_10486d38, data_10024cb0);

extern "C" bool fn_02113b40(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
