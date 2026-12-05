#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021b7f84(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_021b8018(void* p) { return true; }

extern "C" bool fn_021b83e4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_021b8428(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021b8434(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021b8440(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021b844c(void* p) { return false; }

extern "C" bool fn_021b8454(void* p) { return false; }

extern "C" bool fn_021b8464(void* p) { return false; }

extern "C" bool fn_021b846c(void* p) { return false; }

extern "C" bool fn_021b8474(void* p) { return true; }

extern "C" void* fn_021b8480(void*, void*) { return 0; }

extern "C" int fn_021b8488(const void*) { return 0; }

extern "C" bool fn_021b8490(void* p) { return true; }

extern "C" void* fn_021b8498(const void*) { return 0; }

extern "C" bool fn_021b84a0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021b84b4(void*) {}

extern "C" void* fn_021b84b8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021b8804(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104884ac, data_104884b0, data_10041638, Token,
                            data_10485ed4, data_10486d3c, data_10041628, Token, data_10485ed0,
                            data_10486d38, data_10041618);

extern "C" bool fn_021b880c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_021b89ac(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_021b8a40(void* p) { return true; }

extern "C" bool fn_021b8e0c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_021b8e50(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021b8e5c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021b8e68(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021b8e74(void* p) { return false; }

extern "C" bool fn_021b8e7c(void* p) { return false; }

extern "C" bool fn_021b8e8c(void* p) { return false; }

extern "C" bool fn_021b8e94(void* p) { return false; }

extern "C" bool fn_021b8e9c(void* p) { return true; }

extern "C" void* fn_021b8ea8(void*, void*) { return 0; }

extern "C" int fn_021b8eb0(const void*) { return 0; }

extern "C" bool fn_021b8eb8(void* p) { return true; }

extern "C" void* fn_021b8ec0(const void*) { return 0; }

extern "C" bool fn_021b8ec8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021b8edc(void*) {}

extern "C" void* fn_021b8ee0(const void*, unsigned int) { return 0; }

extern "C" bool fn_021b922c(void*, const void*) { return true; }

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_021b9360(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x20);
        fn_030eb73c(static_cast<unsigned char*>(object) + 4, 2);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_021b9440(void* p) { return true; }

extern "C" bool fn_021b9674(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021b9680(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021b968c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021b9698(void* p) { return false; }

extern "C" bool fn_021b96a0(void* p) { return false; }

extern "C" bool fn_021b96b0(void* p) { return false; }

extern "C" bool fn_021b96b8(void* p) { return false; }

extern "C" bool fn_021b96c0(void* p) { return true; }

extern "C" void* fn_021b96cc(void*, void*) { return 0; }

extern "C" int fn_021b96d4(const void*) { return 0; }

extern "C" bool fn_021b96dc(void* p) { return true; }

extern "C" void* fn_021b96e4(const void*) { return 0; }

extern "C" bool fn_021b96ec(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021b9700(void*) {}

extern "C" void* fn_021b9704(const void*, unsigned int) { return 0; }

extern "C" bool fn_021b9710(void*, const void*) { return true; }
