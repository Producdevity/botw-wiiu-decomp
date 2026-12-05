extern "C" void fn_03625e00(int);

extern "C" void fn_037d2f24(int value) { fn_03625e00(value + 24); }

extern "C" void fn_037d321c(void* p, unsigned v) { *(unsigned*)((char*)p + 532) = v; }
