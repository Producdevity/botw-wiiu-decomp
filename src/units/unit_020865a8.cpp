#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef unsigned char u8;

typedef int s32;

extern "C" bool fn_03485c18(const void*);

namespace {
struct TargetHolder {
    unsigned char unknown_0[0x68];
    void* target;
};
} // namespace

extern "C" u8 fn_02086304(void* object) {
    s32 result;
    void* target;

    target = static_cast<TargetHolder*>(object)->target;
    result = 1;
    if (target != 0 && fn_03485c18(target) != 0) {
        result = 0;
    }
    return result;
}

extern "C" bool fn_0208634c(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1000fd48[];

extern "C" void* fn_02086354(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1000fd48;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020863b8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0208640c(void* p) { return true; }

extern "C" void fn_02086414(void* p) { *((unsigned char*)p + 11) |= 4; }

extern "C" bool fn_020865fc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02086608(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02086614(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02086620(void*) { return false; }

extern "C" bool fn_02086628(void*) { return false; }

extern "C" bool fn_02086630(void* p) { return true; }

extern "C" bool fn_02086638(void* p) { return false; }

extern "C" bool fn_02086640(void* p) { return false; }

extern "C" bool fn_02086648(void*) { return true; }

extern "C" void fn_02086650(void*) {}

extern "C" void* fn_02086654(void*, void*) { return 0; }

extern "C" int fn_0208665c(const void*) { return 0; }

extern "C" bool fn_02086664(void*, void*, void*) { return true; }

extern "C" void* fn_0208666c(const void*) { return 0; }

extern "C" bool fn_02086674(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02086688(void*) {}

extern "C" void* fn_0208668c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02086694(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048708c, data_10487090, data_1000fcf8, Token,
                            data_10485ed4, data_10486d3c, data_1000fce8, Token, data_10485ed0,
                            data_10486d38, data_1000fcd8);

extern "C" bool fn_0208669c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
