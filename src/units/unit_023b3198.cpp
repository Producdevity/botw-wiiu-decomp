#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009e080[];

extern "C" void* fn_023b2e9c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1009e080;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023b2f08(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023b2f5c(void*, void*) { return true; }

extern "C" void fn_023b302c(void*) {}

extern "C" bool fn_023b33c0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_023b3404(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023b3410(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023b341c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023b3428(void*) { return false; }

extern "C" bool fn_023b3430(void*) { return false; }

extern "C" bool fn_023b3438(void* p) { return true; }

extern "C" bool fn_023b3440(void* p) { return false; }

extern "C" bool fn_023b3448(void* p) { return false; }

extern "C" bool fn_023b3450(void*) { return true; }

extern "C" void fn_023b3458(void*) {}

extern "C" void* fn_023b345c(void*, void*) { return 0; }

extern "C" int fn_023b3464(const void*) { return 0; }

extern "C" bool fn_023b346c(void*, void*, void*) { return true; }

extern "C" void* fn_023b3474(const void*) { return 0; }

extern "C" bool fn_023b347c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023b3490(void*) {}

extern "C" void* fn_023b3494(const void*, unsigned int) { return 0; }

extern "C" bool fn_023b362c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a5f4, data_1048a5f8, data_1009e050, Token,
                            data_10485ed4, data_10486d3c, data_1009e040, Token, data_10485ed0,
                            data_10486d38, data_1009e030);

extern "C" bool fn_023b3634(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
