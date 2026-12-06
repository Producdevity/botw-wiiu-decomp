#include "botw/teardown.h"
#include "botw/string_format.h"
#include "botw/ghs_varargs.h"

extern "C" void fn_030b0c24(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_030b0c40(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_030b0cb8(unsigned int* destination, const unsigned int* source) {
    *destination = *source;
}

namespace {
struct BufferedString {
    char* text;
    void* vtable;
    int capacity;
};
} // namespace

extern "C" int fn_030b0dac(char* buffer, int capacity, const char* format,
                           GhsArgumentList* arguments);

extern "C" int fn_030b0df8(void* string, const char* format, GhsArgumentList* arguments) {
    BufferedString* target = static_cast<BufferedString*>(string);
    return fn_030b0dac(target->text, target->capacity, format, arguments);
}

extern "C" int fn_030b0e10(void* string, const char* format, ...) {
    GhsArgumentList arguments;
    arguments.overflow_area = (char*)&__builtin_va_alist;
    arguments.register_area = (char*)&__va_intreg;
    arguments.used_gprs = 2;
    arguments.used_fprs = 0;
    return fn_030b0df8(string, format, &arguments);
}

namespace {
struct ArgumentList {
    unsigned char used_gprs;
    unsigned char used_fprs;
    char* overflow_area;
    char* register_area;
};
} // namespace

extern "C" int fn_030b0e98(void* string, const char* format, ArgumentList* arguments);

extern "C" int fn_030b0f34(void* string, const char* format, ...) {
    ArgumentList arguments;
    arguments.overflow_area = (char*)&__builtin_va_alist;
    arguments.register_area = (char*)&__va_intreg;
    arguments.used_gprs = 2;
    arguments.used_fprs = 0;
    return fn_030b0e98(string, format, &arguments);
}

namespace {
struct Buffer {
    unsigned char* bytes;
    const void* dispatch;
    int capacity;
};
} // namespace

extern "C" void fn_030b0fbc(const void* receiver) {
    const Buffer* buffer = static_cast<const Buffer*>(receiver);
    unsigned char* bytes = buffer->bytes;
    const int length = buffer->capacity;
    bytes[length - 1] = 0;
}

extern "C" int fn_030b0fd4(int, int, const char*, GhsArgumentList*);

namespace {
struct String {
    int first;
    unsigned char unknown_4[4];
    int second;
};
} // namespace

extern "C" int fn_030b1048(void* string, const char* format, GhsArgumentList* arguments) {
    String* s = static_cast<String*>(string);
    return fn_030b0fd4(s->first, s->second, format, arguments);
}

extern "C" int fn_030b1048(void* string, const char* format, GhsArgumentList* arguments);

extern "C" int fn_030b1060(void* string, const char* format, ...) {
    GhsArgumentList arguments;
    arguments.overflow_area = (char*)&__builtin_va_alist;
    arguments.register_area = (char*)&__va_intreg;
    arguments.used_gprs = 2;
    arguments.used_fprs = 0;
    return fn_030b1048(string, format, &arguments);
}

extern "C" int fn_030b10e8(void* string, const char* format, ArgumentList* arguments);

extern "C" int fn_030b1188(void* string, const char* format, ...) {
    ArgumentList arguments;
    arguments.overflow_area = (char*)&__builtin_va_alist;
    arguments.register_area = (char*)&__va_intreg;
    arguments.used_gprs = 2;
    arguments.used_fprs = 0;
    return fn_030b10e8(string, format, &arguments);
}

// Observed behavior: count bytes before a zero terminator. Original types and names are unknown.
extern "C" unsigned fn_030b18c0(const unsigned char* text) {
    unsigned length = 0;
    while (text[length])
        ++length;
    return length;
}

extern "C" void fn_030b5be0(int);

extern "C" void fn_030b3e14(int value) { fn_030b5be0(value); }

extern "C" void fn_030b5e38(int);

extern "C" void fn_030b3e18(int value) { fn_030b5e38(value); }

extern "C" int fn_030b4a80(void* object, void* other) {
    return (*(unsigned short*)object) - (*(unsigned short*)other);
}
