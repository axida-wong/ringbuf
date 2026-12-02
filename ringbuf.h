#ifndef RINGBUF_H
#define RINGBUF_H

#include <stdbool.h>
#include <stddef.h>

#define RINGBUF_CAPACITY 4

typedef struct ringbuf 
{
	int data[RINGBUF_CAPACITY];
	size_t head; // 下一次读取位置
	size_t tail; // 下一次写入位置
	size_t count; // 当前有多少个数据
} RingBuf;

extern RingBuf rb; // 都初始化为0

// 成功返回 true, 满了返回false
bool ringbuf_push(RingBuf *rb, int value);

// 成功返回true,把取出的值写入*out;空了返回
// false
bool ringbuf_pop(RingBuf *rb, int *out);

#endif
