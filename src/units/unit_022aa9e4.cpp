#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100721a8[];

extern "C" void* fn_022aa4c8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100721a8;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022aa538(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_022aa58c(void*, void*) { return true; }

extern "C" void fn_022aa774(void*) {}

extern "C" bool fn_022aac0c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_022aac50(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_022aac94(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022aaca0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022aacac(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022aacb8(void*) { return false; }

extern "C" bool fn_022aacc0(void*) { return false; }

extern "C" bool fn_022aacc8(void* p) { return true; }

extern "C" bool fn_022aacd0(void* p) { return false; }

extern "C" bool fn_022aacd8(void* p) { return false; }

extern "C" bool fn_022aace0(void*) { return true; }

extern "C" void fn_022aace8(void*) {}

extern "C" void* fn_022aacec(void*, void*) { return 0; }

extern "C" int fn_022aacf4(const void*) { return 0; }

extern "C" bool fn_022aacfc(void*, void*, void*) { return true; }

extern "C" void* fn_022aad04(const void*) { return 0; }

extern "C" bool fn_022aad0c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022aad20(void*) {}

extern "C" void* fn_022aad24(const void*, unsigned int) { return 0; }

extern "C" bool fn_022ab04c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489688, data_1048968c, data_10072160, Token,
                            data_10485ed4, data_10486d3c, data_10072150, Token, data_10485ed0,
                            data_10486d38, data_10072140);

extern "C" bool fn_022ab054(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
