#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02ba62c8(void* p) { return false; }

extern "C" int fn_02ba62d0(void* p) { return -1; }

extern "C" unsigned char data_10549fec[];

extern "C" void* fn_02ba62dc() { return data_10549fec; }

extern "C" void* fn_02ba62e8() { return data_10549fec; }

extern "C" int fn_02ba62f4(void* p) { return 3; }

extern "C" int fn_02ba6300(void* p) { return 3; }

extern "C" bool fn_02ba630c(void* p) { return false; }

extern "C" int fn_02ba6b08(void* object) {
    return (signed char)(*(unsigned char*)((char*)object + 284));
}

extern "C" void* fn_02ba6b38(void* p) { return (char*)p + 268; }

extern "C" void* fn_02ba6b40(void* p) { return (char*)p + 276; }

extern "C" unsigned char fn_02ba6b48(void* p) { return *((unsigned char*)p + 285); }

extern "C" unsigned char fn_02ba6b50(void* p) { return *((unsigned char*)p + 286); }

extern "C" unsigned char fn_02ba6d08(void* p) {
    return *(unsigned char*)(*(char**)((char*)p + 264) + 0);
}

extern "C" unsigned data_1050e240;

extern "C" float data_1050e244;

extern "C" float data_1050e248;

extern "C" unsigned data_1050e24c;

extern "C" const float data_101b471c;

extern "C" const float data_101b4720;

extern "C" void fn_02ba6d14() {
    data_1050e240 = 0;
    data_1050e244 = data_101b471c;
    data_1050e248 = data_101b4720;
    data_1050e24c = 0x8004efu;
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02ba6ef8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02ba6fcc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02ba6fe0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02ba7024(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02ba7068(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ba7074(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ba7080(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02ba708c(void* p) { return false; }

extern "C" bool fn_02ba7094(void* p) { return false; }

extern "C" bool fn_02ba709c(void* p) { return true; }

extern "C" bool fn_02ba70a4(void* p) { return false; }

extern "C" bool fn_02ba70ac(void* p) { return true; }

extern "C" void* fn_02ba70b8(void*, void*) { return 0; }

extern "C" int fn_02ba70c0(const void*) { return 0; }

extern "C" bool fn_02ba70c8(void* p) { return true; }

extern "C" void* fn_02ba70d0(const void*) { return 0; }

extern "C" bool fn_02ba70d8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ba70ec(void*) {}

extern "C" void* fn_02ba70f0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ba75c8(void*, const void*) { return true; }

extern "C" bool fn_02ba75d0(void* p) { return true; }

extern "C" bool fn_02ba75d8(void* p) { return true; }

extern "C" bool fn_02ba75e0(void* p) { return false; }

extern "C" bool fn_02ba75e8(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_02ba75f0, Token, data_1048fc08, data_1049056c,
                            data_101b469c, Token, data_1048fc04, data_10490568, data_101b468c,
                            Pointer, data_1048fbfc, data_1049055c, data_101b467c, Token,
                            data_1048fbf8, data_10490558, data_101b466c, Token, data_1048fbdc,
                            data_10490534, data_101b465c, Pointer, data_10485ed4, data_10486d3c,
                            data_101b45e4, Token, data_10485ed0, data_10486d38, data_101b45d4);

extern "C" bool fn_02ba75f0(const void*, const RuntimeTag* other) {
    return RuntimeType_02ba75f0::isDerivedFrom(other);
}
