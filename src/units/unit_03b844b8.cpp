#include "botw/teardown.h"

extern "C" void fn_03b75d40(int* counter, char* self) {
    *(unsigned char*)(self + 10332) = 0;
    counter[5] = counter[5] - 1;
}

extern "C" void* data_1047f004;

extern "C" void* fn_03b78368() {
    char* q = (char*)data_1047f004;
    if (!q)
        return 0;
    return *(void**)(q + 28);
}

extern "C" void* data_1047f008;

extern "C" void* fn_03b7b7d4() {
    char* q = (char*)data_1047f008;
    if (!q)
        return 0;
    return *(void**)(q + 28);
}

extern "C" void fn_03b7bda0(int* counter, char* self) {
    *(unsigned char*)(self + 16496) = 0;
    counter[5] = counter[5] - 1;
}

extern "C" float data_103c522c;

extern "C" float fn_03b7e8e0(int useDefault, float base, float scale, float amount) {
    if (useDefault == 0) {
        return data_103c522c;
    }
    return scale * amount + base;
}

extern "C" void* data_1047f00c;

extern "C" void* fn_03b81b30() {
    char* q = (char*)data_1047f00c;
    if (!q)
        return 0;
    return *(void**)(q + 28);
}

extern "C" char* fn_03b884f4(void* context);

extern "C" char* fn_03b81d64(void* object) { return fn_03b884f4(*(char**)((char*)object + 12)); }

extern "C" void fn_03b844f0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03b8455c(void* p) { return (*(unsigned char*)((char*)p + 40) >> 5) & 1; }
