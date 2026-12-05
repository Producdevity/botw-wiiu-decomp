#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_020c5a34(void*, const void*);

extern "C" unsigned char data_10018148[];

extern "C" void* fn_020c7ff4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(64);
        if (!storage)
            return storage;
    }
    fn_020c5a34(storage, arg);
    *(const void**)((char*)storage + 12) = data_10018148;
    return storage;
}

extern "C" void fn_020c5aa4(void* object, unsigned flags);

extern "C" void fn_020c8058(void* object, unsigned flags) {
    teardown::destroy<fn_020c5aa4, 0, 0>(object, flags);
}

extern "C" unsigned data_1049da1c;

extern "C" float data_1049da20;

extern "C" float data_1049da24;

extern "C" unsigned data_1049da28;

extern "C" const float data_10018140;

extern "C" const float data_10018144;

extern "C" void fn_020c80c0() {
    data_1049da1c = 0;
    data_1049da20 = data_10018140;
    data_1049da24 = data_10018144;
    data_1049da28 = 0x8004efu;
}

extern "C" bool fn_020c8100(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020c810c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020c8118(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020c8124(void*) { return false; }

extern "C" bool fn_020c812c(void*) { return false; }

extern "C" bool fn_020c8134(void* p) { return true; }

extern "C" bool fn_020c813c(void* p) { return false; }

extern "C" bool fn_020c8144(void* p) { return false; }

extern "C" bool fn_020c814c(void*) { return true; }

extern "C" void fn_020c8154(void*) {}

extern "C" void* fn_020c8158(void*, void*) { return 0; }

extern "C" int fn_020c8160(const void*) { return 0; }

extern "C" bool fn_020c8168(void*, void*, void*) { return true; }

extern "C" void* fn_020c8170(const void*) { return 0; }

extern "C" bool fn_020c8178(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020c818c(void*) {}

extern "C" void* fn_020c8190(const void*, unsigned int) { return 0; }

extern "C" bool fn_020c8198(void*, const void*) { return true; }

extern "C" unsigned fn_020c81a0(void* p) { return *(unsigned*)((char*)p + 48); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104874c8, data_104874cc, data_10018130, Pointer,
                            data_104873cc, data_104873d0, data_10018120, Pointer, data_104873c4,
                            data_104873c8, data_10018110, Token, data_10485ed4, data_10486d3c,
                            data_10018100, Token, data_10485ed0, data_10486d38, data_100180f0);

extern "C" bool fn_020c81a8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
