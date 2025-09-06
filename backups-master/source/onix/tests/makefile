CFLAGS:= -m32
CFLAGS+= -Qn
# CFLAGS+= -fno-builtin
# CFLAGS+= -fno-stack-protector
# CFLAGS+= -nostdlib
CFLAGS+= -fno-pic
# CFLAGS+= -fno-pie
# CFLAGS+= -nostdinc
CFLAGS+= -fno-asynchronous-unwind-tables
CFLAGS+= -mpreferred-stack-boundary=2
CFLAGS+= -fomit-frame-pointer
CFLAGS:=$(strip $(CFLAGS))

.PHONY: hello.s
hello.s: hello.c
	gcc $(CFLAGS) -S $< -o $@

.PHONY: params.s
params.s: params.c
	gcc $(CFLAGS) -S $< -o $@
