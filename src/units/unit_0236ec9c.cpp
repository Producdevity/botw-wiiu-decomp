#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0236e178(void* p) { return true; }

extern "C" int fn_02c1b6c0(void*, void*);

extern "C" void fn_0344ae90(void*, void*);

extern "C" void* fn_037966a8(void*);

extern "C" const unsigned char data_10549dd0[];

extern "C" void fn_0236eacc(void** object) {
    void* owner = *object;
    if (fn_02c1b6c0(owner, 0) != 0) {
        void* target = fn_037966a8(owner);
        if (target != 0) {
            fn_0344ae90(target, (void*)data_10549dd0);
        }
    }
}

extern "C" bool fn_0236ecf0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0236ecfc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0236ed08(void* p) { return false; }

extern "C" bool fn_0236ed10(void* p) { return false; }

extern "C" bool fn_0236ed18(void* p) { return true; }

extern "C" bool fn_0236ed20(void* p) { return false; }

extern "C" bool fn_0236ed28(void* p) { return false; }

extern "C" bool fn_0236ed30(void* p) { return true; }

extern "C" void* fn_0236ed3c(void*, void*) { return 0; }

extern "C" int fn_0236ed44(const void*) { return 0; }

extern "C" bool fn_0236ed4c(void* p) { return true; }

extern "C" void* fn_0236ed54(const void*) { return 0; }

extern "C" bool fn_0236ed5c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0236ed70(void*) {}

extern "C" void* fn_0236ed74(const void*, unsigned int) { return 0; }

extern "C" bool fn_0236ed7c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a1c4, data_1048a1c0, data_10091580, Token,
                            data_10485ed4, data_10486d3c, data_10091570, Token, data_10485ed0,
                            data_10486d38, data_10091560);

extern "C" bool fn_0236ed84(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
