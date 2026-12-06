#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0231be20(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10084ad4[];

extern "C" void* fn_0231be30(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10084ad4;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0231be9c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0231bef0(void*, void*) { return true; }

namespace {
struct ValueResetTarget {
    char unknown_0[16];
    int value_10;
};
} // namespace

extern "C" void fn_02e1aa0c(int, int);

extern "C" void fn_03075c08();

extern "C" void fn_03075d8c();

extern "C" int fn_03075dd8();

extern "C" void fn_0231bef8(void* object) {
    fn_02e1aa0c(0, 0);
    if (fn_03075dd8() == 0) {
        static_cast<ValueResetTarget*>(object)->value_10 = 0;
        fn_03075d8c();
        return;
    }
    fn_03075c08();
}

extern "C" bool fn_0231c2fc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0231c308(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0231c314(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0231c320(void*) { return false; }

extern "C" bool fn_0231c328(void*) { return false; }

extern "C" bool fn_0231c330(void* p) { return true; }

extern "C" void fn_0231c338(void*) {}

extern "C" bool fn_0231c340(void* p) { return false; }

extern "C" bool fn_0231c348(void* p) { return false; }

extern "C" bool fn_0231c350(void*) { return true; }

extern "C" void fn_0231c358(void*) {}

extern "C" void* fn_0231c35c(void*, void*) { return 0; }

extern "C" int fn_0231c364(const void*) { return 0; }

extern "C" bool fn_0231c36c(void*, void*, void*) { return true; }

extern "C" void* fn_0231c374(const void*) { return 0; }

extern "C" bool fn_0231c37c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0231c390(void*) {}

extern "C" void* fn_0231c394(const void*, unsigned int) { return 0; }

extern "C" bool fn_0231c39c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489d90, data_10489d94, data_10084ab0, Token,
                            data_10485ed4, data_10486d3c, data_10084aa0, Token, data_10485ed0,
                            data_10486d38, data_10084a90);

extern "C" bool fn_0231c3a4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
