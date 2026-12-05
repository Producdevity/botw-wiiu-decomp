#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"

extern "C" void fn_04216b18(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_04216e70(void* p, unsigned v) { *(unsigned*)((char*)p + 8) = v; }

extern "C" void fn_04216e78(void* p, float v) { *(float*)((char*)p + 20) = v; }

extern "C" void fn_04216e80(void* p, unsigned v) { *(unsigned*)((char*)p + 24) = v; }

extern "C" void fn_04216e88(void* p, unsigned v) { *(unsigned*)((char*)p + 12) = v; }

extern "C" void fn_042173c8(void* context);

extern "C" void fn_0421744c(void* context);

extern "C" void fn_042174ec(void* context) {
    __schedule_barrier();
    fn_042173c8(context);
    fn_0421744c(context);
}

extern "C" int data_104809e4;

extern "C" int data_104809e8;

extern "C" void fn_042175e8(int value, int index) {
    data_104809e4 = value;
    data_104809e8 = index;
}

typedef int s32;

extern "C" void fn_0428e428(void*);

extern "C" s32 data_105bd4f8;

extern "C" s32 data_105bd5d4;

extern "C" s32 data_105bd61c;

extern "C" s32 data_105c9af8;

extern "C" s32 data_105c9b10;

extern "C" s32 data_105d3af0;

extern "C" s32 data_105d56b8;

extern "C" s32 data_105d5e54;

extern "C" s32 data_105d8e44;

extern "C" void fn_04217654(void) {
    fn_0428e428(&data_105d56b8);
    fn_0428e428(&data_105bd4f8);
    fn_0428e428(&data_105bd61c);
    fn_0428e428(&data_105bd5d4);
    fn_0428e428(&data_105c9b10);
    fn_0428e428(&data_105d3af0);
    fn_0428e428(&data_105c9af8);
    fn_0428e428(&data_105d8e44);
    fn_0428e428(&data_105d5e54);
}

extern "C" void fn_04217d20(void*, void*, int);

extern "C" void fn_042179fc(void* self) {
    char* object = (char*)self;
    void* start = *(void**)(object + 0xC);
    fn_04217d20(self, start, *(char**)(object + 0x28) - (char*)start);
    *(void**)(object + 0x28) = *(void**)(object + 0xC);
    *(int*)(object + 0x30) = 0;
}

extern "C" void* const data_104809ec[];

extern "C" void* fn_04217bb8(void* p, int index) { return data_104809ec[index]; }

extern "C" void fn_04217de8(void*) {}

extern "C" void fn_04217dec(void*) {}
