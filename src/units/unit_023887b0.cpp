#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10095ba4[];

extern "C" void* fn_023886c8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10095ba4;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0238872c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" void fn_0307be1c(void* context);

extern "C" int fn_02388780(void* context) {
    fn_0307be1c(context);
    return true;
}

extern "C" bool fn_023887a4(void*, void*) { return true; }

extern "C" bool fn_023889c4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023889d0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023889dc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023889e8(void*) { return false; }

extern "C" bool fn_023889f0(void*) { return false; }

extern "C" void fn_023889fc(void*) {}

extern "C" bool fn_02388a00(void* p) { return false; }

extern "C" bool fn_02388a08(void* p) { return false; }

extern "C" bool fn_02388a10(void*) { return true; }

extern "C" void fn_02388a18(void*) {}

extern "C" void* fn_02388a1c(void*, void*) { return 0; }

extern "C" int fn_02388a24(const void*) { return 0; }

extern "C" bool fn_02388a2c(void*, void*, void*) { return true; }

extern "C" void* fn_02388a34(const void*) { return 0; }

extern "C" bool fn_02388a3c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02388a50(void*) {}

extern "C" void* fn_02388a54(const void*, unsigned int) { return 0; }

extern "C" bool fn_02388a60(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a328, data_1048a32c, data_10095b80, Token,
                            data_10485ed4, data_10486d3c, data_10095b70, Token, data_10485ed0,
                            data_10486d38, data_10095b60);

extern "C" bool fn_02388a68(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
