#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_02106efc(void* p) { return (char*)p + 16; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100220d4[];

extern "C" void* fn_02106f04(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100220d4;
    *(unsigned char*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02106f70(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02106fc4(void* p) { return true; }

extern "C" void fn_021070c0(int a0) {}

extern "C" void fn_021070c4(void*) {}

extern "C" unsigned data_1049f690;

extern "C" float data_1049f694;

extern "C" float data_1049f698;

extern "C" unsigned data_1049f69c;

extern "C" const float data_100220cc;

extern "C" const float data_100220d0;

extern "C" void fn_021070c8() {
    data_1049f690 = 0;
    data_1049f694 = data_100220cc;
    data_1049f698 = data_100220d0;
    data_1049f69c = 0x8004efu;
}

extern "C" bool fn_02107108(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02107114(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02107120(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0210712c(void* p) { return false; }

extern "C" bool fn_02107134(void* p) { return false; }

extern "C" bool fn_0210713c(void* p) { return true; }

extern "C" bool fn_02107144(void* p) { return false; }

extern "C" bool fn_0210714c(void* p) { return false; }

extern "C" bool fn_02107154(void* p) { return true; }

extern "C" void* fn_02107160(void*, void*) { return 0; }

extern "C" int fn_02107168(const void*) { return 0; }

extern "C" bool fn_02107170(void* p) { return true; }

extern "C" void* fn_02107178(const void*) { return 0; }

extern "C" bool fn_02107180(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02107194(void*) {}

extern "C" void* fn_02107198(const void*, unsigned int) { return 0; }

extern "C" bool fn_021071a0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487874, data_10487878, data_100220bc, Token,
                            data_10485ed4, data_10486d3c, data_100220ac, Token, data_10485ed0,
                            data_10486d38, data_1002209c);

extern "C" bool fn_021071a8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
