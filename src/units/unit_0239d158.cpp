#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0239cf1c(void* p) { return false; }

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_0239c92c(void* object, unsigned flags);

extern "C" void fn_0239d068(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x28);
        fn_0239c92c(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" unsigned data_104befe4;

extern "C" float data_104befe8;

extern "C" float data_104befec;

extern "C" unsigned data_104beff0;

extern "C" const float data_100995dc;

extern "C" const float data_100995e0;

extern "C" void fn_0239d158() {
    data_104befe4 = 0;
    data_104befe8 = data_100995dc;
    data_104befec = data_100995e0;
    data_104beff0 = 0x8004efu;
}

extern "C" bool fn_0239d198(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0239d1a4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0239d1b0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0239d1bc(void* p) { return false; }

extern "C" bool fn_0239d1c4(void* p) { return false; }

extern "C" bool fn_0239d1cc(void* p) { return true; }

extern "C" bool fn_0239d1d4(void* p) { return false; }

extern "C" bool fn_0239d1dc(void* p) { return false; }

extern "C" bool fn_0239d1e4(void* p) { return true; }

extern "C" void* fn_0239d1f0(void*, void*) { return 0; }

extern "C" int fn_0239d1f8(const void*) { return 0; }

extern "C" bool fn_0239d200(void* p) { return true; }

extern "C" void* fn_0239d208(const void*) { return 0; }

extern "C" bool fn_0239d210(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0239d224(void*) {}

extern "C" void* fn_0239d228(const void*, unsigned int) { return 0; }

extern "C" bool fn_0239d230(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048a45c, data_1048a460, data_100995b4, Pointer,
                            data_1048a454, data_1048a458, data_1009958c, Pointer, data_1048a41c,
                            data_1048a420, data_1009957c, Token, data_10485ed4, data_10486d3c,
                            data_1009956c, Token, data_10485ed0, data_10486d38, data_1009955c);

extern "C" bool fn_0239d238(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
