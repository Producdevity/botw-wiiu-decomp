#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02311970(void*, void*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10082b4c[];

extern "C" void* fn_02311978(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10082b4c;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023119e4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02311a38(void*, void*) { return true; }

namespace {
struct ValueResetTarget {
    char unknown_0[16];
    int value_10;
};
} // namespace

extern "C" void fn_02e1aa0c(int, int);

extern "C" void fn_03075f34();

extern "C" int fn_03075f54();

extern "C" void fn_03075f7c();

extern "C" void fn_02311a40(void* object) {
    fn_02e1aa0c(0, 0);
    if (fn_03075f54() != 0) {
        fn_03075f7c();
        return;
    }
    static_cast<ValueResetTarget*>(object)->value_10 = 0;
    fn_03075f34();
}

extern "C" void fn_02311bf4(void*) {}

extern "C" bool fn_02311e24(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02311e30(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02311e3c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02311e48(void*) { return false; }

extern "C" bool fn_02311e50(void*) { return false; }

extern "C" bool fn_02311e58(void* p) { return true; }

extern "C" bool fn_02311e60(void* p) { return false; }

extern "C" bool fn_02311e68(void* p) { return false; }

extern "C" bool fn_02311e70(void*) { return true; }

extern "C" void fn_02311e78(void*) {}

extern "C" void* fn_02311e7c(void*, void*) { return 0; }

extern "C" int fn_02311e84(const void*) { return 0; }

extern "C" bool fn_02311e8c(void*, void*, void*) { return true; }

extern "C" void* fn_02311e94(const void*) { return 0; }

extern "C" bool fn_02311e9c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02311eb0(void*) {}

extern "C" void* fn_02311eb4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02311ebc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489ce0, data_10489ce4, data_10082b28, Token,
                            data_10485ed4, data_10486d3c, data_10082b18, Token, data_10485ed0,
                            data_10486d38, data_10082b08);

extern "C" bool fn_02311ec4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
