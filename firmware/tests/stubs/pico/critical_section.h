#ifndef PS_HOST_CRITICAL_SECTION_H
#define PS_HOST_CRITICAL_SECTION_H
typedef struct { unsigned held; } critical_section_t;
void critical_section_init(critical_section_t *);
void critical_section_enter_blocking(critical_section_t *);
void critical_section_exit(critical_section_t *);
#endif
