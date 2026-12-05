#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10050848[];

extern "C" void* fn_021fc714(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10050848;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021fc780(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021fc7d4(void*, void*) { return true; }

extern "C" void fn_021fc800(void*) {}

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" unsigned char data_10050834[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_021fc804(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10050834;
    }
    fn_030e9b44(self, (char*)self + 16, &key);
}

extern "C" bool fn_021fc898(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021fc8a4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021fc8b0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021fc8bc(void*) { return false; }

extern "C" bool fn_021fc8c4(void*) { return false; }

extern "C" bool fn_021fc8cc(void* p) { return true; }

extern "C" bool fn_021fc8d4(void* p) { return false; }

extern "C" bool fn_021fc8dc(void* p) { return false; }

extern "C" bool fn_021fc8e4(void*) { return true; }

extern "C" void fn_021fc8ec(void*) {}

extern "C" void* fn_021fc8f0(void*, void*) { return 0; }

extern "C" int fn_021fc8f8(const void*) { return 0; }

extern "C" bool fn_021fc900(void*, void*, void*) { return true; }

extern "C" void* fn_021fc908(const void*) { return 0; }

extern "C" bool fn_021fc910(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021fc924(void*) {}

extern "C" void* fn_021fc928(const void*, unsigned int) { return 0; }

extern "C" bool fn_021fc930(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488a18, data_10488a1c, data_10050824, Token,
                            data_10485ed4, data_10486d3c, data_10050814, Token, data_10485ed0,
                            data_10486d38, data_10050804);

extern "C" bool fn_021fc938(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
