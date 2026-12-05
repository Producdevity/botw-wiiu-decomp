#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/lookup_payload.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10085154[];

extern "C" void* fn_0231d64c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10085154;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0231d6b0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0231d798(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0231d7a4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0231d7b0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0231d7bc(void*) { return false; }

extern "C" bool fn_0231d7c4(void*) { return false; }

extern "C" bool fn_0231d7cc(void*, void*) { return true; }

extern "C" void fn_0231d7d8(void*) {}

extern "C" bool fn_0231d7e0(void* p) { return false; }

extern "C" bool fn_0231d7e8(void* p) { return false; }

extern "C" bool fn_0231d7f0(void*) { return true; }

extern "C" void fn_0231d7f8(void*) {}

extern "C" void* fn_0231d7fc(void*, void*) { return 0; }

extern "C" int fn_0231d804(const void*) { return 0; }

extern "C" bool fn_0231d80c(void*, void*, void*) { return true; }

extern "C" void* fn_0231d814(const void*) { return 0; }

extern "C" bool fn_0231d81c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0231d830(void*) {}

extern "C" void* fn_0231d834(const void*, unsigned int) { return 0; }

extern "C" bool fn_0231d840(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489db8, data_10489dbc, data_10085130, Token,
                            data_10485ed4, data_10486d3c, data_10085120, Token, data_10485ed0,
                            data_10486d38, data_10085110);

extern "C" bool fn_0231d848(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_0231d97c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_0231d9d8(void*, void*) { return true; }

extern "C" unsigned data_104b8bd4;

extern "C" float data_104b8bd8;

extern "C" float data_104b8bdc;

extern "C" unsigned data_104b8be0;

extern "C" const float data_100852c4;

extern "C" const float data_100852c8;

extern "C" void fn_0231debc() {
    data_104b8bd4 = 0;
    data_104b8bd8 = data_100852c4;
    data_104b8bdc = data_100852c8;
    data_104b8be0 = 0x8004efu;
}

extern "C" bool fn_0231defc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_0231df40(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0231df4c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0231df58(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0231df64(void*) { return false; }

extern "C" bool fn_0231df6c(void*) { return false; }

extern "C" bool fn_0231df74(void* p) { return true; }

extern "C" bool fn_0231df7c(void* p) { return false; }

extern "C" bool fn_0231df84(void* p) { return false; }

extern "C" bool fn_0231df8c(void*) { return true; }

extern "C" void fn_0231df94(void*) {}

extern "C" void* fn_0231df98(void*, void*) { return 0; }

extern "C" int fn_0231dfa0(const void*) { return 0; }

extern "C" bool fn_0231dfa8(void*, void*, void*) { return true; }

extern "C" void* fn_0231dfb0(const void*) { return 0; }

extern "C" bool fn_0231dfb8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0231dfcc(void*) {}

extern "C" void* fn_0231dfd0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0231e168(void*, const void*) { return true; }

extern "C" void* fn_0231e170(void* p) { return (char*)p + 20; }
