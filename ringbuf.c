#include <stdbool.h>
#include "ringbuf.h"

RingBuf rb = {0}; // 都初始化为0

// 成功返回 true, 满了返回false
bool ringbuf_push(RingBuf *rb, int value)
{
	if(rb->count == RINGBUF_CAPACITY)
		return false;

	rb->data[rb->tail] = value;
	rb->count++;
	rb->tail = (rb->tail + 1) % RINGBUF_CAPACITY;
	return true;
}
// 成功返回true,把取出的值写入*out;空了返回
// false
bool ringbuf_pop(RingBuf *rb, int *out)
{
	if(rb->count == 0)
		return false;

	*out = rb->data[rb->head];
	rb->count--;
	rb->head = (rb->head + 1) % RINGBUF_CAPACITY;
	return true;
}