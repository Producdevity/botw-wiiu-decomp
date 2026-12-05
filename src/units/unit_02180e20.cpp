#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10037ff0[];

extern "C" void* fn_02180c00(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10037ff0;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02180c70(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02180cc4(void*, void*) { return true; }

extern "C" void fn_02180e18(void*) {}

extern "C" unsigned data_104a5c00;

extern "C" float data_104a5c04;

extern "C" float data_104a5c08;

extern "C" unsigned data_104a5c0c;

extern "C" const float data_10037fe8;

extern "C" const float data_10037fec;

extern "C" void fn_02180e20() {
    data_104a5c00 = 0;
    data_104a5c04 = data_10037fe8;
    data_104a5c08 = data_10037fec;
    data_104a5c0c = 0x8004efu;
}

extern "C" bool fn_02180e60(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02180e6c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02180e78(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02180e84(void*) { return false; }

extern "C" bool fn_02180e8c(void*) { return false; }

extern "C" bool fn_02180e94(void* p) { return true; }

extern "C" bool fn_02180e9c(void* p) { return false; }

extern "C" bool fn_02180ea4(void* p) { return false; }

extern "C" bool fn_02180eac(void*) { return true; }

extern "C" void fn_02180eb4(void*) {}

extern "C" void* fn_02180eb8(void*, void*) { return 0; }

extern "C" int fn_02180ec0(const void*) { return 0; }

extern "C" bool fn_02180ec8(void*, void*, void*) { return true; }

extern "C" void* fn_02180ed0(const void*) { return 0; }

extern "C" bool fn_02180ed8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02180eec(void*) {}

extern "C" void* fn_02180ef0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02180ef8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488138, data_1048813c, data_10037fd4, Token,
                            data_10485ed4, data_10486d3c, data_10037fc4, Token, data_10485ed0,
                            data_10486d38, data_10037fb4);

extern "C" bool fn_02180f00(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
