#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" bool fn_0202fa98(void*) { return false; }

extern "C" int fn_020330b0(void*);

extern "C" void fn_03804564(void*);

namespace {
struct Component {
    char unknown_0[0x7C];
    void* model;
};

struct Actor {
    char unknown_0[0x3A0];
    Component* component;
};
} // namespace

extern "C" void fn_0203355c(void* object) {
    if (fn_020330b0(object) != 0) {
        Component* component = ((Actor*)object)->component;
        if (component != 0) {
            void* model = component->model;
            if (model != 0) {
                fn_03804564(model);
            }
        }
    }
}

extern "C" void fn_02033d34(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02033d48(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_02033e44(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_02033f18(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02033f2c(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" BufferedSafeString* fn_02034000(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" bool fn_02034108(void*) { return false; }

extern "C" bool fn_02034114(void*) { return false; }

extern "C" bool fn_0203411c(void*) { return false; }

extern "C" bool fn_0203412c(void*) { return false; }

extern "C" const float data_100064f4;

extern "C" float fn_02034218(void* p) { return data_100064f4; }

extern "C" bool fn_02034490(float* value, float target, float step) {
    const float current = *value;
    float next;
    if (current < target) {
        next = current + step;
        if (!(target > next) || next < current) {
            *value = target;
            return true;
        }
    } else if (current > target) {
        next = current - step;
        if (!(next > target) || current < next) {
            *value = target;
            return true;
        }
    } else {
        return true;
    }
    *value = next;
    return false;
}
