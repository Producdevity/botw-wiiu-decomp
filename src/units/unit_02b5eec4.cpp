extern "C" void* data_10463d08[];

extern "C" void* fn_02b5bb20(int index) { return data_10463d08[index]; }

extern "C" void fn_02b5bbcc(int, int, int);

extern "C" void fn_02b5bec0(int value, int index) { fn_02b5bbcc(value, index, 0); }

extern "C" void fn_02b5bec8(int value, int index) { fn_02b5bbcc(value, index, 1); }

extern "C" void fn_02b5bc54(void*, int);

extern "C" void fn_02b5bed0(int value) { fn_02b5bc54((void*)value, 0); }

extern "C" void fn_02b5bed8(int value) { fn_02b5bc54((void*)value, 1); }

extern "C" void* fn_02b5bcc8(void* context, int index);

extern "C" void* fn_02b5bee0(void* context) { return fn_02b5bcc8(context, 0); }

extern "C" void fn_02b5bee8(int value) { fn_02b5bcc8((void*)value, 1); }

extern "C" void fn_02b5bd38(int, int, int);

extern "C" void fn_02b5bef0(int value, int index) { fn_02b5bd38(value, index, 0); }

extern "C" void fn_02b5bef8(int value, int index) { fn_02b5bd38(value, index, 1); }

extern "C" void fn_02b5be40(void*, int);

extern "C" void fn_02b5bf08(int value) { fn_02b5be40((void*)value, 0); }

extern "C" int fn_02b5c744(int, int);

extern "C" void fn_02b5c9b0(int value) { fn_02b5c744(value, 0); }

extern "C" void fn_02b5d704(int value) { fn_02b5c744(value, 1); }

extern "C" void* fn_02b5c17c(void* context);

extern "C" bool fn_02b5d70c(void* context);

extern "C" bool fn_02b5d770(void* context) { return fn_02b5d70c(fn_02b5c17c(context)); }

extern "C" bool fn_02b5d794(void* context);

extern "C" bool fn_02b5d7f8(void* context) { return fn_02b5d794(fn_02b5c17c(context)); }
