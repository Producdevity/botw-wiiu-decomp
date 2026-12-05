#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02345140(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" unsigned data_104b9bec;

extern "C" float data_104b9bf0;

extern "C" float data_104b9bf4;

extern "C" unsigned data_104b9bf8;

extern "C" const float data_1008ac98;

extern "C" const float data_1008ac9c;

extern "C" void fn_023452d0() {
    data_104b9bec = 0;
    data_104b9bf0 = data_1008ac98;
    data_104b9bf4 = data_1008ac9c;
    data_104b9bf8 = 0x8004efu;
}

extern "C" bool fn_02345310(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0234531c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02345328(void* p) { return false; }

extern "C" bool fn_02345330(void* p) { return false; }

extern "C" bool fn_02345338(void* p) { return true; }

extern "C" bool fn_02345340(void* p) { return true; }

extern "C" bool fn_02345348(void* p) { return false; }

extern "C" bool fn_02345350(void* p) { return false; }

extern "C" bool fn_02345358(void* p) { return true; }

extern "C" void* fn_02345364(void*, void*) { return 0; }

extern "C" int fn_0234536c(const void*) { return 0; }

extern "C" bool fn_02345374(void* p) { return true; }

extern "C" void* fn_0234537c(const void*) { return 0; }

extern "C" bool fn_02345384(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02345398(void*) {}

extern "C" void* fn_0234539c(const void*, unsigned int) { return 0; }

extern "C" bool fn_023453a4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(OnetimeStopASSyncPlayRuntimeType, Token, data_10489f94, data_10489f98,
                            data_1008ac58, Token, data_104877bc, data_104877c0, data_1008ac48,
                            Pointer, data_1048739c, data_104873a0, data_1008ac38, Token,
                            data_10487388, data_10487384, data_1008ac28, Token, data_10487130,
                            data_10487158, data_1008ac18, Pointer, data_10485ed4, data_10486d3c,
                            data_1008ac08, Token, data_10485ed0, data_10486d38, data_1008abf8);

extern "C" bool fn_023453fc(const void*, const RuntimeTag* other) {
    return OnetimeStopASSyncPlayRuntimeType::isDerivedFrom(other);
}
