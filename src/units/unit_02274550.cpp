#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned fn_02274304(void* p) { return *(unsigned*)(*(char**)((char*)p + 256) + 0); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10069748[];

extern "C" void* fn_02274310(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10069748;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0227437c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" int fn_022743d0(void* object) {
    *(int*)(*(char**)((char*)object + 16)) = 4;
    return 1;
}

extern "C" void fn_030ea164(void*, void*, void*);

extern "C" unsigned char data_10069724[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02274510(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10069724;
    }
    fn_030ea164(self, (char*)self + 16, &key);
}

extern "C" unsigned data_104b1ca8;

extern "C" float data_104b1cac;

extern "C" float data_104b1cb0;

extern "C" unsigned data_104b1cb4;

extern "C" const float data_10069740;

extern "C" const float data_10069744;

extern "C" void fn_02274550() {
    data_104b1ca8 = 0;
    data_104b1cac = data_10069740;
    data_104b1cb0 = data_10069744;
    data_104b1cb4 = 0x8004efu;
}

extern "C" bool fn_02274590(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0227459c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022745a8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022745b4(void*) { return false; }

extern "C" bool fn_022745bc(void*) { return false; }

extern "C" bool fn_022745c4(void* p) { return true; }

extern "C" bool fn_022745cc(void* p) { return false; }

extern "C" bool fn_022745d4(void* p) { return false; }

extern "C" bool fn_022745dc(void*) { return true; }

extern "C" void fn_022745e4(void*) {}

extern "C" void* fn_022745e8(void*, void*) { return 0; }

extern "C" int fn_022745f0(const void*) { return 0; }

extern "C" bool fn_022745f8(void*, void*, void*) { return true; }

extern "C" void* fn_02274600(const void*) { return 0; }

extern "C" bool fn_02274608(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0227461c(void*) {}

extern "C" void* fn_02274620(const void*, unsigned int) { return 0; }

extern "C" bool fn_02274628(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489330, data_10489334, data_10069714, Token,
                            data_10485ed4, data_10486d3c, data_10069704, Token, data_10485ed0,
                            data_10486d38, data_100696f4);

extern "C" bool fn_02274630(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
