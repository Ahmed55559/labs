#ifndef MY_HELPERS_H
#define MY_HELPERS_H

#define REG(base, offset) \
    (*(volatile uint32_t *)((base) + (offset)))

#endif