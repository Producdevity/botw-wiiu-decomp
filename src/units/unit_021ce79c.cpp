#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021cddec(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021cde40(void* p) { return true; }

extern "C" void fn_03195b04(void*);

typedef void* (*Getter)(void*);

extern "C" void fn_021cde48(void** owner) {
    void* actor = *owner;
    void* state = ((Getter)(*(void**)((char*)*(void**)((char*)actor + 232) + 1052)))(actor);
    if (state != 0) {
        *(int*)((char*)state + 256) = 512;
    }
    actor = *owner;
    void* controller = ((Getter)(*(void**)((char*)*(void**)((char*)actor + 232) + 780)))(actor);
    if (controller != 0) {
        fn_03195b04(controller);
    }
}

extern "C" bool fn_021ce7f0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021ce7fc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021ce808(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021ce814(void* p) { return false; }

extern "C" bool fn_021ce81c(void* p) { return false; }

extern "C" bool fn_021ce824(void* p) { return true; }

extern "C" bool fn_021ce82c(void* p) { return false; }

extern "C" bool fn_021ce834(void* p) { return false; }

extern "C" bool fn_021ce83c(void* p) { return true; }

extern "C" void* fn_021ce848(void*, void*) { return 0; }

extern "C" int fn_021ce850(const void*) { return 0; }

extern "C" bool fn_021ce858(void* p) { return true; }

extern "C" void* fn_021ce860(const void*) { return 0; }

extern "C" bool fn_021ce868(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021ce87c(void*) {}

extern "C" void* fn_021ce880(const void*, unsigned int) { return 0; }

extern "C" bool fn_021ce888(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048860c, data_10488610, data_100458ec, Token,
                            data_10485ed4, data_10486d3c, data_100458dc, Token, data_10485ed0,
                            data_10486d38, data_100458cc);

extern "C" bool fn_021ce890(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
