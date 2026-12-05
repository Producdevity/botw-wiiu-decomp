#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10066268[];

extern "C" void* fn_02265cbc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10066268;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02265d20(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02265de0(void*, void*) { return true; }

extern "C" unsigned data_104b133c;

extern "C" float data_104b1340;

extern "C" float data_104b1344;

extern "C" unsigned data_104b1348;

extern "C" const float data_10066260;

extern "C" const float data_10066264;

extern "C" void fn_02265dec() {
    data_104b133c = 0;
    data_104b1340 = data_10066260;
    data_104b1344 = data_10066264;
    data_104b1348 = 0x8004efu;
}

extern "C" bool fn_02265e2c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02265e38(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02265e44(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02265e50(void*) { return false; }

extern "C" bool fn_02265e58(void*) { return false; }

extern "C" void fn_02265e64(void*) {}

extern "C" bool fn_02265e68(void* p) { return false; }

extern "C" bool fn_02265e70(void* p) { return false; }

extern "C" bool fn_02265e78(void*) { return true; }

extern "C" void fn_02265e80(void*) {}

extern "C" void* fn_02265e84(void*, void*) { return 0; }

extern "C" int fn_02265e8c(const void*) { return 0; }

extern "C" bool fn_02265e94(void*, void*, void*) { return true; }

extern "C" void* fn_02265e9c(const void*) { return 0; }

extern "C" bool fn_02265ea4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02265eb8(void*) {}

extern "C" void* fn_02265ebc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02265ec8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104891dc, data_104891e0, data_10066250, Token,
                            data_10485ed4, data_10486d3c, data_10066240, Token, data_10485ed0,
                            data_10486d38, data_10066230);

extern "C" bool fn_02265ed0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
