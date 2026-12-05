#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"
#include "botw/sentinel_record.h"
#include "botw/vtable_construction.h"

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009c818[];

extern "C" void* fn_023aa234(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0379468c, 16, data_1009c818>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023aa298(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023aa2ec(void*, void*) { return true; }

extern "C" void fn_023aa304(void*) {}

extern "C" unsigned data_104bfd40;

extern "C" float data_104bfd44;

extern "C" float data_104bfd48;

extern "C" unsigned data_104bfd4c;

extern "C" const float data_1009c810;

extern "C" const float data_1009c814;

extern "C" void fn_023aa30c() {
    sentinel_record::initialize<&data_104bfd40, &data_104bfd44, &data_104bfd48, &data_104bfd4c,
                                &data_1009c810, &data_1009c814>();
}

extern "C" bool fn_023aa34c(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_023aa358(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_023aa364(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_023aa370(void*) { return false; }

extern "C" bool fn_023aa378(void*) { return false; }

extern "C" bool fn_023aa380(void* p) { return true; }

extern "C" bool fn_023aa388(void* p) { return false; }

extern "C" bool fn_023aa390(void* p) { return false; }

extern "C" bool fn_023aa398(void*) { return true; }

extern "C" void fn_023aa3a0(void*) {}

extern "C" void* fn_023aa3a4(void*, void*) { return 0; }

extern "C" int fn_023aa3ac(const void*) { return 0; }

extern "C" bool fn_023aa3b4(void*, void*, void*) { return true; }

extern "C" void* fn_023aa3bc(const void*) { return 0; }

extern "C" bool fn_023aa3c4(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_023aa3d8(void*) {}

extern "C" void* fn_023aa3dc(const void*, unsigned int) { return 0; }

extern "C" bool fn_023aa3e4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a56c, data_1048a570, data_1009c800, Token,
                            data_10485ed4, data_10486d3c, data_1009c7f0, Token, data_10485ed0,
                            data_10486d38, data_1009c7e0);

extern "C" bool fn_023aa3ec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
