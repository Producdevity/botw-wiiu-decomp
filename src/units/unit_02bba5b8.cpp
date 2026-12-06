#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02bb6328(void* p) { *((unsigned char*)p + 0) = 0; }

extern "C" void* fn_02bb63c0(void* context);

extern "C" void* fn_02bb63cc(void* context);

extern "C" void* fn_02bb63d8(void* context) { return fn_02bb63cc(fn_02bb63c0(context)); }

extern "C" void fn_02bb63fc(void* context);

extern "C" void fn_02bb6434(void* context);

extern "C" void fn_02bb646c(void* context) {
    __schedule_barrier();
    fn_02bb63fc(context);
    fn_02bb6434(context);
}

extern "C" void fn_02bb64a0(void* self, unsigned int* value, unsigned char* out) {
    unsigned int v = *value;
    unsigned char result = v;
    if (v >= 4) {
        result = 1;
    }
    *out = result;
}

namespace {
struct SlotIndexPair {
    char unknown_0[0x140];
    short value_140;
    short value_142;
};
} // namespace

extern "C" void fn_02bb64bc(void* self, unsigned char* state) {
    switch (*state) {
    case 2:
        if (static_cast<SlotIndexPair*>(self)->value_140 == -1) {
            *state = 1;
        }
        break;
    case 3:
        if (static_cast<SlotIndexPair*>(self)->value_142 == -1) {
            *state = 1;
        }
        break;
    }
}

extern "C" void fn_02bb64a0(void* self, unsigned int* value, unsigned char* out);

extern "C" void fn_02bb64bc(void* self, unsigned char* state);

namespace {
struct Holder {
    char unknown_0[0x220];
    unsigned int* first;
    unsigned int* second;
    char unknown_228[0x6D];
    unsigned char first_state;
    unsigned char second_state;
};
} // namespace

extern "C" void fn_02bb64fc(void* self) {
    Holder* holder = static_cast<Holder*>(self);
    fn_02bb64a0(self, holder->first, &holder->first_state);
    fn_02bb64a0(self, holder->second, &holder->second_state);
    fn_02bb64bc(self, &holder->first_state);
    fn_02bb64bc(self, &holder->second_state);
}

extern "C" bool fn_02bb661c(void* p, unsigned mask) {
    unsigned char bits = mask;
    return (*(unsigned char*)((char*)p + 0) & bits) != 0;
}

extern "C" bool fn_02bb672c(void* p, unsigned mask) {
    unsigned char bits = mask;
    return (*(unsigned char*)((char*)p + 0) & bits) == 0;
}

namespace {
struct InferredObject {
    unsigned char value;
};
} // namespace

extern "C" void fn_02bb6744(InferredObject* object, unsigned int bits) {
    object->value = static_cast<unsigned char>(object->value | bits);
}

extern "C" void fn_02bb6a44(void* context);

extern "C" void fn_02bb6afc(void* context);

extern "C" void fn_02bb6bb4(void* context) {
    __schedule_barrier();
    fn_02bb6a44(context);
    fn_02bb6afc(context);
}

extern "C" void fn_02bb6d88(void* context);

extern "C" void fn_02bb6d9c(void* context);

extern "C" void fn_02bb6db0(void* context) {
    __schedule_barrier();
    fn_02bb6d88(context);
    fn_02bb6d9c(context);
}

extern "C" int fn_02bb6de4() { return 0; }

typedef int s32;

extern "C" int fn_02bb7560(void*);

extern "C" int fn_02bb7580(void*);

extern "C" void fn_02bb75a0(void*);

extern "C" void fn_02bb75e4(void* object) {
    s32 first = fn_02bb7560(object);

    if ((first | fn_02bb7580(object)) != 0) {
        fn_02bb75a0(object);
    }
}

extern "C" void fn_02bb95f0(char* self, char* out) {
    float from = *(float*)(self + 76);
    *(float*)(out + 36) = from + ((*(float*)(self + 244) - from) * *(float*)(self + 488));
}

extern "C" void fn_02bb960c(char* self, char* out) {
    float from = *(float*)(self + 80);
    *(float*)(out + 40) = from + (*(float*)(self + 248) - from) * *(float*)(self + 488);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02bba86c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02bba940(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02bbaa3c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02bbab10(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02bbab24(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02bbab68(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02bbabac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bbabb8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bbabc4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bbabd0(void* p) { return false; }

extern "C" bool fn_02bbabd8(void* p) { return false; }

extern "C" bool fn_02bbabe0(void* p) { return true; }

extern "C" bool fn_02bbabe8(void* p) { return false; }

extern "C" bool fn_02bbabf0(void* p) { return true; }

extern "C" void* fn_02bbabfc(void*, void*) { return 0; }

extern "C" int fn_02bbac04(const void*) { return 0; }

extern "C" bool fn_02bbac0c(void* p) { return true; }

extern "C" void* fn_02bbac14(const void*) { return 0; }

extern "C" bool fn_02bbac1c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bbac30(void*) {}

extern "C" void* fn_02bbac34(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bbaf5c(void*, const void*) { return true; }

extern "C" bool fn_02bbaf64(void* p) { return true; }

extern "C" bool fn_02bbaf6c(void* p) { return true; }

extern "C" bool fn_02bbaf78(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fc34, data_10490598, data_101b6dc0, Pointer,
                            data_1048fbf8, data_10490558, data_101b6db0, Pointer, data_1048fbdc,
                            data_10490534, data_101b6da0, Token, data_10485ed4, data_10486d3c,
                            data_101b6d18, Token, data_10485ed0, data_10486d38, data_101b6ca0);

extern "C" bool fn_02bbaf80(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" const float data_101b6e00;

extern "C" float fn_02bbb0c0(void* p) { return data_101b6e00; }
