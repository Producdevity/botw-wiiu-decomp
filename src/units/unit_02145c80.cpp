#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1002c788[];

extern "C" void* fn_02145b78(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1002c788;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02145bdc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02145c30(void*, void*) { return true; }

extern "C" void fn_02145c78(void*) {}

extern "C" bool fn_02145e94(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02145ea0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02145eac(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02145eb8(void*) { return false; }

extern "C" bool fn_02145ec0(void*) { return false; }

extern "C" bool fn_02145ec8(void* p) { return true; }

extern "C" bool fn_02145ed0(void* p) { return false; }

extern "C" bool fn_02145ed8(void* p) { return false; }

extern "C" bool fn_02145ee0(void*) { return true; }

extern "C" void fn_02145ee8(void*) {}

extern "C" void* fn_02145eec(void*, void*) { return 0; }

extern "C" int fn_02145ef4(const void*) { return 0; }

extern "C" bool fn_02145efc(void*, void*, void*) { return true; }

extern "C" void* fn_02145f04(const void*) { return 0; }

extern "C" bool fn_02145f0c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02145f20(void*) {}

extern "C" void* fn_02145f24(const void*, unsigned int) { return 0; }

extern "C" bool fn_02145f2c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487cc0, data_10487cc4, data_1002c764, Token,
                            data_10485ed4, data_10486d3c, data_1002c754, Token, data_10485ed0,
                            data_10486d38, data_1002c744);

extern "C" bool fn_02145f34(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
