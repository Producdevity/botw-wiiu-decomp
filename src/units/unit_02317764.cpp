#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10083bc8[];

extern "C" void* fn_02317560(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10083bc8;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023175c4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" unsigned data_104b7bf4;

extern "C" float data_104b7bf8;

extern "C" float data_104b7bfc;

extern "C" unsigned data_104b7c00;

extern "C" const float data_10083bc0;

extern "C" const float data_10083bc4;

extern "C" void fn_02317764() {
    data_104b7bf4 = 0;
    data_104b7bf8 = data_10083bc0;
    data_104b7bfc = data_10083bc4;
    data_104b7c00 = 0x8004efu;
}

extern "C" bool fn_023177a4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023177b0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023177bc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023177c8(void*) { return false; }

extern "C" bool fn_023177d0(void*) { return false; }

extern "C" bool fn_023177d8(void*, void*) { return true; }

extern "C" void fn_023177e4(void*) {}

extern "C" bool fn_023177ec(void* p) { return false; }

extern "C" bool fn_023177f4(void* p) { return false; }

extern "C" bool fn_023177fc(void*) { return true; }

extern "C" void fn_02317804(void*) {}

extern "C" void* fn_02317808(void*, void*) { return 0; }

extern "C" int fn_02317810(const void*) { return 0; }

extern "C" bool fn_02317818(void*, void*, void*) { return true; }

extern "C" void* fn_02317820(const void*) { return 0; }

extern "C" bool fn_02317828(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0231783c(void*) {}

extern "C" void* fn_02317840(const void*, unsigned int) { return 0; }

extern "C" bool fn_0231784c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489d28, data_10489d2c, data_10083b9c, Token,
                            data_10485ed4, data_10486d3c, data_10083b8c, Token, data_10485ed0,
                            data_10486d38, data_10083b7c);

extern "C" bool fn_02317854(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
