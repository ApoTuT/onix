#ifndef ONIX_TYPE_H
#define ONIX_TYPE_H
#define EOF -1
#define EOS '\0'
#define NULL 0
#define TRUE 1
#define FALSE 0
#define bool _Bool
#define _packed __attribute__((packed))
#define _ofp __attribute__((optimize("omit-frame-pointer")))
typedef unsigned int size_t;
typedef char int8;
typedef unsigned char u8;
typedef short int16;
typedef unsigned short u16;
typedef int int32;
typedef unsigned int u32;
typedef long long int64;
typedef unsigned long long u64;

typedef u32 time_t;
#endif
