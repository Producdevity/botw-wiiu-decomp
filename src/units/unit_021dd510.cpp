#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100497c0[];

extern "C" void* fn_021dd3ec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100497c0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021dd450(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

typedef signed char s8;

typedef int s32;

extern "C" void fn_03072a38(void);

extern "C" void fn_03792fa0(void*, int);

extern "C" char* data_1047c258;

extern "C" s32 fn_021dd4a4(void) {
    s8* manager = (s8*)data_1047c258;

    if (manager != 0) {
        fn_03792fa0(manager, 0);
        fn_03792fa0(manager, 1);
        fn_03792fa0(manager, 2);
    }
    fn_03072a38();
    return 1;
}

extern "C" bool fn_021dd504(void*, void*) { return true; }

extern "C" bool fn_021dd724(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021dd730(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021dd73c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021dd748(void*) { return false; }

extern "C" bool fn_021dd750(void*) { return false; }

extern "C" void fn_021dd75c(void*) {}

extern "C" bool fn_021dd760(void* p) { return false; }

extern "C" bool fn_021dd768(void* p) { return false; }

extern "C" bool fn_021dd770(void*) { return true; }

extern "C" void fn_021dd778(void*) {}

extern "C" void* fn_021dd77c(void*, void*) { return 0; }

extern "C" int fn_021dd784(const void*) { return 0; }

extern "C" bool fn_021dd78c(void*, void*, void*) { return true; }

extern "C" void* fn_021dd794(const void*) { return 0; }

extern "C" bool fn_021dd79c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021dd7b0(void*) {}

extern "C" void* fn_021dd7b4(const void*, unsigned int) { return 0; }

extern "C" bool fn_021dd7c0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488734, data_10488738, data_1004979c, Token,
                            data_10485ed4, data_10486d3c, data_1004978c, Token, data_10485ed0,
                            data_10486d38, data_1004977c);

extern "C" bool fn_021dd7c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
