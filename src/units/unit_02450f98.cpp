#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0215c38c(void* object, unsigned flags);

extern "C" void fn_0245098c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0215c38c, 0, 0>(object, release_flags);
}

extern "C" unsigned data_104c828c;

extern "C" float data_104c8290;

extern "C" float data_104c8294;

extern "C" unsigned data_104c8298;

extern "C" const float data_100b92ec;

extern "C" const float data_100b92f0;

extern "C" void fn_02450f98() {
    data_104c828c = 0;
    data_104c8290 = data_100b92ec;
    data_104c8294 = data_100b92f0;
    data_104c8298 = 0x8004efu;
}

extern "C" bool fn_02450fd8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02450fe4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02450ff0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02450ffc(void* p) { return false; }

extern "C" bool fn_02451004(void* p) { return false; }

extern "C" bool fn_0245100c(void* p) { return true; }

extern "C" bool fn_02451014(void* p) { return false; }

extern "C" bool fn_0245101c(void* p) { return false; }

extern "C" bool fn_02451024(void* p) { return true; }

extern "C" void* fn_02451030(void*, void*) { return 0; }

extern "C" int fn_02451038(const void*) { return 0; }

extern "C" bool fn_02451040(void* p) { return true; }

extern "C" void* fn_02451048(const void*) { return 0; }

extern "C" bool fn_02451050(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02451064(void*) {}

extern "C" void* fn_02451068(const void*, unsigned int) { return 0; }

extern "C" bool fn_02451220(void*, const void*) { return true; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02451310(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_024513e4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048aeb4, data_1048aeb8, data_100b9230, Pointer,
                            data_10487e98, data_10487e9c, data_100b9220, Pointer, data_10485ed4,
                            data_10486d3c, data_100b9210, Pointer, data_10485ed0, data_10486d38,
                            data_100b9200);

extern "C" bool fn_024513f8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
