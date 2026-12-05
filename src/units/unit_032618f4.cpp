#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/lookup_payload.h"

extern "C" bool fn_032612b0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032612bc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032612c8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032612d4(void* p) { return false; }

extern "C" bool fn_032612dc(void* p) { return false; }

extern "C" bool fn_032612e4(void* p) { return true; }

extern "C" bool fn_032612ec(void* p) { return false; }

extern "C" bool fn_032612f4(void* p) { return false; }

extern "C" bool fn_032612fc(void* p) { return true; }

extern "C" void* fn_03261308(void*, void*) { return 0; }

extern "C" int fn_03261310(const void*) { return 0; }

extern "C" bool fn_03261318(void* p) { return true; }

extern "C" void* fn_03261320(const void*) { return 0; }

extern "C" bool fn_03261328(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0326133c(void*) {}

extern "C" void* fn_03261340(const void*, unsigned int) { return 0; }

extern "C" bool fn_03261348(void*, const void*) { return true; }

extern "C" unsigned data_1054c8e0;

extern "C" float data_1054c8e4;

extern "C" float data_1054c8e8;

extern "C" unsigned data_1054c8ec;

extern "C" const float data_10299b38;

extern "C" const float data_10299b3c;

extern "C" void fn_032618f4() {
    data_1054c8e0 = 0;
    data_1054c8e4 = data_10299b38;
    data_1054c8e8 = data_10299b3c;
    data_1054c8ec = 0x8004efu;
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104879f8, data_104879fc, data_10299b00, Token,
                            data_10485ed4, data_10486d3c, data_10299af0, Token, data_10485ed0,
                            data_10486d38, data_10299ae0);

extern "C" bool fn_03261934(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject* object, unsigned flags);

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_032619f0(void* object, unsigned flags) {
    if (object) {
        unsigned char* bytes = static_cast<unsigned char*>(object);
        void* handle = bytes + 28;
        fn_039883bc(reinterpret_cast<DualInterfaceObject*>(bytes + 56), 2);
        fn_0378da14(handle);
        fn_030eb73c(bytes + 4, 2);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_03261d84(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<0>(owner, output, key);
}

extern "C" bool fn_03261dc8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}
