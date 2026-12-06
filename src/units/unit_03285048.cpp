#include "botw/runtime_type_chain.h"
#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"

extern "C" bool fn_0328291c(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10486e40, data_1048766c, data_1029fd58, Pointer,
                            data_10486e3c, data_10487328, data_1029fd48, Pointer, data_10485cd8,
                            data_10485cdc, data_1029fd38, Pointer, data_10485cd0, data_10485cd4,
                            data_1029fd28);

extern "C" bool fn_03282954(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_03282a60(void* p) { return false; }

extern "C" const float data_1029fd70;

extern "C" float fn_03282aa4(void* p) { return data_1029fd70; }

extern "C" bool fn_03282ab0(void* p) { return false; }

extern "C" bool fn_03282ab8(void* p) { return false; }

extern "C" bool fn_03282ac8(void* p) { return false; }

extern "C" bool fn_03282ad0(void* p) { return false; }

extern "C" void fn_034ceb00(void*);

extern "C" void fn_034ced48(void*);

namespace {
struct FirstSecondReleaseTarget {
    char unknown_0[0x540];
    void* first;
    void* second;
};
} // namespace

extern "C" void fn_03283c60(void* object) {
    FirstSecondReleaseTarget* self = static_cast<FirstSecondReleaseTarget*>(object);

    void* first = self->first;
    if (first != 0) {
        fn_034ceb00(first);
        self->first = 0;
    }
    void* second = self->second;
    if (second != 0) {
        fn_034ced48(second);
        self->second = 0;
    }
}

namespace {
struct InferredObject {
    unsigned char unknown_0[1385];
    unsigned char value;
};
} // namespace

extern "C" bool fn_03283de8(const InferredObject* object) { return object->value == 3u; }

extern "C" bool fn_03284480(void* p, unsigned mask) {
    unsigned char bits = mask;
    return (*(unsigned char*)((char*)p + 1389) & bits) != 0;
}

extern "C" unsigned fn_032847cc(void* p) { return *(unsigned*)((char*)p + 1344); }

extern "C" unsigned fn_032847d4(void* p) { return *(unsigned*)((char*)p + 1348); }

extern "C" void fn_03486fe8(void*, void*);

extern "C" void fn_03487098(void*, void*);

extern "C" void fn_0348c528(void*, int);

extern "C" void fn_032847dc(void* object, void* target) {
    fn_03486fe8(target, static_cast<FirstSecondReleaseTarget*>(object)->first);
    fn_03487098(target, static_cast<FirstSecondReleaseTarget*>(object)->second);
    fn_0348c528(target, 1);
}

extern "C" const unsigned char data_102a0984[];

extern "C" const unsigned char data_102a0994[];

extern "C" const unsigned char data_102a09ac[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_03796418(void* object, unsigned flags);

struct Opaque_032850a0 {
    const void* vtable_0;
    unsigned char unknown_4[232];
    const void* vtable_ec;
    const void* vtable_f0;
    unsigned char unknown_f4[1108];
    unsigned char handle_548[4];
};

extern "C" void fn_032850a0(Opaque_032850a0* self, unsigned flags) {
    if (self) {
        self->vtable_0 = data_102a0984;
        self->vtable_f0 = data_102a0994;
        self->vtable_ec = data_102a09ac;
        fn_0378da14(self->handle_548);
        fn_03796418(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" bool fn_032852f0(void* p) { return true; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03285408(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_032854dc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_032857e8(void* p) { return false; }

extern "C" const float data_102a049c;

extern "C" float fn_0328582c(void* p) { return data_102a049c; }
