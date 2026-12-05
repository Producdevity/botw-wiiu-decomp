#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02199df0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02199e44(void* p) { return true; }

typedef int s32;

extern "C" void fn_02b78780(void*);

extern "C" int fn_02e17774(void*);

extern "C" void fn_02e17784(void*, void*);

extern "C" int fn_02e19674(void*);

extern "C" void fn_02e19684(void*, void*);

extern "C" void fn_02e1cb18(void*, void*, void*);

extern "C" void fn_02e40f54(void*, void*);

extern "C" void fn_0306b6b8(void);

extern "C" const unsigned char data_10263910;

extern "C" void* data_10467c80;

extern "C" s32 data_1003c1cc;

extern "C" void fn_02199e4c(s32 base) {
    struct {
        const void* f8;
        const void* fC;
    } sp;

    fn_02e1cb18((void*)1, (void*)(base + 0x14), (void*)1);
    fn_0306b6b8();
    sp.fC = &data_10263910;
    sp.f8 = &data_1003c1cc;
    fn_02b78780(&sp.f8);
    if (fn_02e19674(0) != 0) {
        fn_02e17784((void*)(fn_02e17774(0) - 1), 0);
        fn_02e19684(0, 0);
    }
    if (data_10467c80 != 0) {
        fn_02e40f54(data_10467c80, (void*)(base + 0x14));
    }
}

extern "C" int fn_02e402c0(void*);

extern "C" void fn_030ea2cc(void*);

extern "C" void* data_10467c80;

extern "C" void fn_02199ef0(void* object) {
    if (((void*)data_10467c80 != 0) && (fn_02e402c0(data_10467c80) != 0)) {
        fn_030ea2cc(object);
    }
}

extern "C" bool fn_0219a33c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_0219a380(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0219a3c4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0219a3d0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0219a3dc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0219a3e8(void* p) { return false; }

extern "C" bool fn_0219a3f0(void* p) { return false; }

extern "C" bool fn_0219a3f8(void* p) { return true; }

extern "C" bool fn_0219a400(void* p) { return false; }

extern "C" bool fn_0219a408(void* p) { return false; }

extern "C" bool fn_0219a410(void* p) { return true; }

extern "C" void* fn_0219a41c(void*, void*) { return 0; }

extern "C" int fn_0219a424(const void*) { return 0; }

extern "C" bool fn_0219a42c(void* p) { return true; }

extern "C" void* fn_0219a434(const void*) { return 0; }

extern "C" bool fn_0219a43c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0219a450(void*) {}

extern "C" void* fn_0219a454(const void*, unsigned int) { return 0; }

extern "C" bool fn_0219a92c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104882e4, data_104882e8, data_1003c1bc, Token,
                            data_10485ed4, data_10486d3c, data_1003c1ac, Token, data_10485ed0,
                            data_10486d38, data_1003c19c);

extern "C" bool fn_0219a934(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
