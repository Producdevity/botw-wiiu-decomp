#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_100be84c;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0246f878(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_100be84c;
    void* member = (char*)storage + 16;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0246f90c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0246f960(void* p) { return true; }

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" unsigned char data_100be83c[];

extern "C" void fn_0246fcf0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100be83c;
    }
    fn_030e9aa8(self, (char*)self + 16, &key);
}

extern "C" bool fn_0246fd84(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0246fd90(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0246fd9c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0246fda8(void* p) { return false; }

extern "C" bool fn_0246fdb0(void* p) { return false; }

extern "C" bool fn_0246fdb8(void* p) { return true; }

extern "C" bool fn_0246fdc0(void* p) { return false; }

extern "C" bool fn_0246fdc8(void* p) { return false; }

extern "C" bool fn_0246fdd0(void* p) { return true; }

extern "C" void* fn_0246fddc(void*, void*) { return 0; }

extern "C" int fn_0246fde4(const void*) { return 0; }

extern "C" bool fn_0246fdec(void* p) { return true; }

extern "C" void* fn_0246fdf4(const void*) { return 0; }

extern "C" bool fn_0246fdfc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0246fe10(void*) {}

extern "C" void* fn_0246fe14(const void*, unsigned int) { return 0; }

extern "C" bool fn_0246fe1c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b084, data_1048b080, data_100be814, Token,
                            data_10485ed4, data_10486d3c, data_100be804, Token, data_10485ed0,
                            data_10486d38, data_100be7f4);

extern "C" bool fn_0246fe24(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
