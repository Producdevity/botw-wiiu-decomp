#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02407158(void* object, unsigned flags);

extern "C" void fn_02406344(void* object, unsigned flags) {
    teardown::destroy<fn_02407158, 0, 0>(object, flags);
}

extern "C" void fn_0240648c(void* object);

extern "C" void fn_024071b0(void* object, void* other);

extern "C" void fn_02406660(void* object, void* other) {
    fn_0240648c(object);
    fn_024071b0(object, other);
}

extern "C" void fn_024073d8(void* object);

extern "C" void fn_0240639c(void* object);

extern "C" void fn_0240671c(void* object) {
    __schedule_barrier();
    fn_024073d8(object);
    fn_0240639c(object);
}

extern "C" unsigned char data_100ab784[];

extern "C" unsigned char data_100ab798[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_024073dc(void* arg0);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_02406750(void* self) {
    SafeString key;
    if (true) {
        fn_024073dc(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100ab784;
        fn_030e9be0(self, (char*)self + 228, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100ab798;
    }
    fn_030e9d18(self, (char*)self + 232, &key);
}

extern "C" bool fn_02406f0c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02406f18(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02406f24(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02406f30(void* p) { return false; }

extern "C" bool fn_02406f38(void* p) { return false; }

extern "C" bool fn_02406f40(void* p) { return true; }

extern "C" bool fn_02406f48(void* p) { return false; }

extern "C" bool fn_02406f50(void* p) { return false; }

extern "C" bool fn_02406f58(void* p) { return true; }

extern "C" void* fn_02406f64(void*, void*) { return 0; }

extern "C" int fn_02406f6c(const void*) { return 0; }

extern "C" bool fn_02406f74(void* p) { return true; }

extern "C" void* fn_02406f7c(const void*) { return 0; }

extern "C" bool fn_02406f84(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02406f98(void*) {}

extern "C" void* fn_02406f9c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02406fa4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048aa40, data_1048aa44, data_100ab758, Pointer,
                            data_1048aa38, data_1048aa3c, data_100ab748, Pointer, data_1048aa24,
                            data_1048aa20, data_100ab738, Token, data_10485ed4, data_10486d3c,
                            data_100ab728, Token, data_10485ed0, data_10486d38, data_100ab718);

extern "C" bool fn_02406fac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
