#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100421b8[];

extern "C" void* fn_021bb858(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100421b8;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021bb8c8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021bb91c(void*, void*) { return true; }

extern "C" void fn_021bb960(void*) {}

extern "C" unsigned data_104a9654;

extern "C" float data_104a9658;

extern "C" float data_104a965c;

extern "C" unsigned data_104a9660;

extern "C" const float data_100421b0;

extern "C" const float data_100421b4;

extern "C" void fn_021bbbc8() {
    data_104a9654 = 0;
    data_104a9658 = data_100421b0;
    data_104a965c = data_100421b4;
    data_104a9660 = 0x8004efu;
}

extern "C" bool fn_021bbc08(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_021bbc4c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021bbc58(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021bbc64(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021bbc70(void*) { return false; }

extern "C" bool fn_021bbc78(void*) { return false; }

extern "C" bool fn_021bbc80(void* p) { return true; }

extern "C" bool fn_021bbc88(void* p) { return false; }

extern "C" bool fn_021bbc90(void* p) { return false; }

extern "C" bool fn_021bbc98(void*) { return true; }

extern "C" void fn_021bbca0(void*) {}

extern "C" void* fn_021bbca4(void*, void*) { return 0; }

extern "C" int fn_021bbcac(const void*) { return 0; }

extern "C" bool fn_021bbcb4(void*, void*, void*) { return true; }

extern "C" void* fn_021bbcbc(const void*) { return 0; }

extern "C" bool fn_021bbcc4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021bbcd8(void*) {}

extern "C" void* fn_021bbcdc(const void*, unsigned int) { return 0; }

extern "C" bool fn_021bbe74(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104884f0, data_104884f4, data_10042188, Token,
                            data_10485ed4, data_10486d3c, data_10042178, Token, data_10485ed0,
                            data_10486d38, data_10042168);

extern "C" bool fn_021bbe7c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
