#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10095fa8[];

extern "C" void* fn_02389b8c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10095fa8;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02389bf0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" void fn_0307deb8(void* context);

extern "C" int fn_02389c44(void* context) {
    fn_0307deb8(context);
    return true;
}

extern "C" bool fn_02389c68(void*, void*) { return true; }

extern "C" bool fn_02389e88(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02389e94(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02389ea0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02389eac(void*) { return false; }

extern "C" bool fn_02389eb4(void*) { return false; }

extern "C" void fn_02389ec0(void*) {}

extern "C" bool fn_02389ec4(void* p) { return false; }

extern "C" bool fn_02389ecc(void* p) { return false; }

extern "C" bool fn_02389ed4(void*) { return true; }

extern "C" void fn_02389edc(void*) {}

extern "C" void* fn_02389ee0(void*, void*) { return 0; }

extern "C" int fn_02389ee8(const void*) { return 0; }

extern "C" bool fn_02389ef0(void*, void*, void*) { return true; }

extern "C" void* fn_02389ef8(const void*) { return 0; }

extern "C" bool fn_02389f00(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02389f14(void*) {}

extern "C" void* fn_02389f18(const void*, unsigned int) { return 0; }

extern "C" bool fn_02389f24(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a340, data_1048a344, data_10095f84, Token,
                            data_10485ed4, data_10486d3c, data_10095f74, Token, data_10485ed0,
                            data_10486d38, data_10095f64);

extern "C" bool fn_02389f2c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
