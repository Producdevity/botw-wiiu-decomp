#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0227f708(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_0227f860(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0227f8b4(void* p) { return true; }

typedef void* (*Getter)(void*);

extern "C" void fn_032fdfbc(void* object, int flag);

extern "C" void fn_0227ff40(void* self) {
    void* object = *(void**)self;
    void* const* vtable = *(void* const* const*)((char*)object + 232);
    void* result = ((Getter)vtable[263])(object);
    if (result)
        fn_032fdfbc((char*)result + 8, 0);
}

extern "C" bool fn_0228037c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_022803c0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022803cc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022803d8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022803e4(void* p) { return false; }

extern "C" bool fn_022803ec(void* p) { return false; }

extern "C" bool fn_022803f4(void* p) { return true; }

extern "C" bool fn_022803fc(void* p) { return false; }

extern "C" bool fn_02280404(void* p) { return false; }

extern "C" bool fn_0228040c(void* p) { return true; }

extern "C" void* fn_02280418(void*, void*) { return 0; }

extern "C" int fn_02280420(const void*) { return 0; }

extern "C" bool fn_02280428(void* p) { return true; }

extern "C" void* fn_02280430(const void*) { return 0; }

extern "C" bool fn_02280438(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0228044c(void*) {}

extern "C" void* fn_02280450(const void*, unsigned int) { return 0; }

extern "C" bool fn_022805e8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048942c, data_10489428, data_1006bce0, Token,
                            data_10485ed4, data_10486d3c, data_1006bcd0, Token, data_10485ed0,
                            data_10486d38, data_1006bcc0);

extern "C" bool fn_022805f0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
