#include "botw/teardown.h"

extern "C" void fn_02af90e0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02af90f4(void* p) { return true; }

extern "C" bool fn_02af915c(void* p) { return false; }

extern "C" unsigned fn_02af92f4(void* p) { return *(unsigned*)((char*)p + 56); }

extern "C" int fn_02afad90(int unused, int value) {
    if (value == 3) {
        return 2;
    }
    return 0;
}

extern "C" bool fn_02afb09c(void* p) { return false; }

extern "C" const float data_101a9808;

extern "C" float fn_02afb0a4(void* p) { return data_101a9808; }

extern "C" bool fn_02afb0b0(void* p) { return false; }

extern "C" bool fn_02afb0b8(void* p) { return false; }

extern "C" bool fn_02afb0c4(void* p) { return false; }

extern "C" bool fn_02afb0cc(void* p) { return true; }

extern "C" unsigned fn_02afb154(void* p) { return *(unsigned*)((char*)p + 44); }

extern "C" unsigned fn_02afb15c(void* p) { return *(unsigned*)((char*)p + 48); }

extern "C" unsigned fn_02afb164(void* p) { return *(unsigned*)((char*)p + 52); }

extern "C" unsigned fn_02afb16c(void* p) { return *(unsigned*)((char*)p + 60); }

extern "C" bool fn_02afb174(void* p) { return false; }

extern "C" bool fn_02afb17c(void* p) { return false; }

extern "C" bool fn_02afb184(void* p) { return false; }

extern "C" bool fn_02afb18c(void* p) { return false; }

extern "C" bool fn_02afb194(void* p) { return false; }

extern "C" bool fn_02afb19c(void* p) { return false; }

extern "C" bool fn_02afb1a4(void* p) { return false; }

extern "C" bool fn_02afb1ac(void* p) { return false; }
