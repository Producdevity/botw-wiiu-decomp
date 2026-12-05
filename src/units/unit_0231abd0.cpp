#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0231aabc(void*, void*) { return true; }

extern "C" void fn_0231aac4(void*) {}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100846a4[];

extern "C" void* fn_0231aac8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100846a4;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0231ab2c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

typedef int s32;

extern "C" void fn_02e1a480(void*, void*);

extern "C" void fn_02e1a4a0(void*);

extern "C" void fn_03075e04(void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 fn_0231ab80(void) {
    struct {
        s32 f8;
        s32 fC;
        const void* f10;
    } sp;

    fn_02e1a480(&sp.f8, 0);
    sp.fC = sp.f8;
    sp.f10 = &data_10263910;
    fn_03075e04(&sp.fC);
    fn_02e1a4a0(0);
    return 1;
}

extern "C" bool fn_0231ade4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0231adf0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0231adfc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0231ae08(void*) { return false; }

extern "C" bool fn_0231ae10(void*) { return false; }

extern "C" bool fn_0231ae18(void*, void*) { return true; }

extern "C" void fn_0231ae24(void*) {}

extern "C" bool fn_0231ae2c(void* p) { return false; }

extern "C" bool fn_0231ae34(void* p) { return false; }

extern "C" bool fn_0231ae3c(void*) { return true; }

extern "C" void fn_0231ae44(void*) {}

extern "C" void* fn_0231ae48(void*, void*) { return 0; }

extern "C" int fn_0231ae50(const void*) { return 0; }

extern "C" bool fn_0231ae58(void*, void*, void*) { return true; }

extern "C" void* fn_0231ae60(const void*) { return 0; }

extern "C" bool fn_0231ae68(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0231ae7c(void*) {}

extern "C" void* fn_0231ae80(const void*, unsigned int) { return 0; }

extern "C" bool fn_0231ae8c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489d70, data_10489d74, data_10084680, Token,
                            data_10485ed4, data_10486d3c, data_10084670, Token, data_10485ed0,
                            data_10486d38, data_10084660);

extern "C" bool fn_0231ae94(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
