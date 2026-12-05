#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020cd3d0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_020cd424(void* p) { return true; }

extern "C" void fn_020cdb00(int a0) {}

extern "C" bool fn_020cdd58(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020cdd64(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020cdd70(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020cdd7c(void* p) { return false; }

extern "C" bool fn_020cdd84(void* p) { return false; }

extern "C" bool fn_020cdd8c(void* p) { return true; }

extern "C" bool fn_020cdd94(void* p) { return false; }

extern "C" bool fn_020cdd9c(void* p) { return false; }

extern "C" bool fn_020cdda4(void* p) { return true; }

extern "C" void* fn_020cddb0(void*, void*) { return 0; }

extern "C" int fn_020cddb8(const void*) { return 0; }

extern "C" bool fn_020cddc0(void* p) { return true; }

extern "C" void* fn_020cddc8(const void*) { return 0; }

extern "C" bool fn_020cddd0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020cdde4(void*) {}

extern "C" void* fn_020cdde8(const void*, unsigned int) { return 0; }

extern "C" bool fn_020cddf0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487514, data_10487510, data_10018ce8, Token,
                            data_10485ed4, data_10486d3c, data_10018cd8, Token, data_10485ed0,
                            data_10486d38, data_10018cc8);

extern "C" bool fn_020cddf8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
