#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"
#include "botw/sentinel_record.h"
#include "botw/vtable_construction.h"

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10096310[];

extern "C" void* fn_0238a534(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0379468c, 16, data_10096310>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0238a598(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0238aca0(void*, void*) { return true; }

extern "C" unsigned data_104bdfe8;

extern "C" float data_104bdfec;

extern "C" float data_104bdff0;

extern "C" unsigned data_104bdff4;

extern "C" const float data_10096308;

extern "C" const float data_1009630c;

extern "C" void fn_0238acac() {
    sentinel_record::initialize<&data_104bdfe8, &data_104bdfec, &data_104bdff0, &data_104bdff4,
                                &data_10096308, &data_1009630c>();
}

extern "C" bool fn_0238acec(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_0238acf8(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_0238ad04(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_0238ad10(void*) { return false; }

extern "C" bool fn_0238ad18(void*) { return false; }

extern "C" void fn_0238ad24(void*) {}

extern "C" bool fn_0238ad28(void* p) { return false; }

extern "C" bool fn_0238ad30(void* p) { return false; }

extern "C" bool fn_0238ad38(void*) { return true; }

extern "C" void fn_0238ad40(void*) {}

extern "C" void* fn_0238ad44(void*, void*) { return 0; }

extern "C" int fn_0238ad4c(const void*) { return 0; }

extern "C" bool fn_0238ad54(void*, void*, void*) { return true; }

extern "C" void* fn_0238ad5c(const void*) { return 0; }

extern "C" bool fn_0238ad64(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_0238ad78(void*) {}

extern "C" void* fn_0238ad7c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0238ad88(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a350, data_1048a354, data_10096280, Token,
                            data_10485ed4, data_10486d3c, data_10096270, Token, data_10485ed0,
                            data_10486d38, data_10096260);

extern "C" bool fn_0238ad90(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
