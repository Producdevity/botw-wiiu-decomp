#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100334e8[];

extern "C" void* fn_02165b34(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100334e8;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02165ba0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02165bf4(void*, void*) { return true; }

extern "C" void fn_02165bfc(void* p) { *(int*)((char*)p + 16) = 0; }

extern "C" int fn_03078030(int);

extern "C" void fn_0307dafc();

extern "C" void fn_030ea2cc(void*);

namespace {
struct StateCounterOwner {
    char unknown_0[16];
    int state;
};
} // namespace

extern "C" void fn_02165c08(void* object) {
    if (static_cast<StateCounterOwner*>(object)->state == 1) {
        if (fn_03078030(0) != 0) {
            fn_030ea2cc(object);
        }
    }
    if (static_cast<StateCounterOwner*>(object)->state == 0) {
        fn_0307dafc();
        static_cast<StateCounterOwner*>(object)->state++;
    }
}

extern "C" void fn_02165c70(void*) {}

extern "C" bool fn_02165e8c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02165e98(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02165ea4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02165eb0(void*) { return false; }

extern "C" bool fn_02165eb8(void*) { return false; }

extern "C" bool fn_02165ec0(void* p) { return true; }

extern "C" bool fn_02165ec8(void* p) { return false; }

extern "C" bool fn_02165ed0(void* p) { return false; }

extern "C" bool fn_02165ed8(void*) { return true; }

extern "C" void fn_02165ee0(void*) {}

extern "C" void* fn_02165ee4(void*, void*) { return 0; }

extern "C" int fn_02165eec(const void*) { return 0; }

extern "C" bool fn_02165ef4(void*, void*, void*) { return true; }

extern "C" void* fn_02165efc(const void*) { return 0; }

extern "C" bool fn_02165f04(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02165f18(void*) {}

extern "C" void* fn_02165f1c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02165f24(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487f6c, data_10487f70, data_100334c4, Token,
                            data_10485ed4, data_10486d3c, data_100334b4, Token, data_10485ed0,
                            data_10486d38, data_100334a4);

extern "C" bool fn_02165f2c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
