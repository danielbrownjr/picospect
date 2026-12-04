#ifndef PS_ENDPOINT_STUB_H
#define PS_ENDPOINT_STUB_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#define DAP_PACKET_SIZE 64u
#define DAP_PACKET_COUNT 1u
#define DAP_INTERFACE_SUBCLASS 0u
#define DAP_INTERFACE_PROTOCOL 0u
#define TUSB_CLASS_VENDOR_SPECIFIC 255u
#define TUSB_DESC_ENDPOINT 5u
#define TUSB_XFER_BULK 2u
typedef struct { uint32_t wptr, rptr; } buffer_t;
typedef struct { uint8_t bLength,bDescriptorType,bInterfaceNumber,bAlternateSetting,bNumEndpoints,bInterfaceClass,bInterfaceSubClass,bInterfaceProtocol,iInterface; } tusb_desc_interface_t;
typedef struct __attribute__((packed)) { uint8_t bLength,bDescriptorType,bEndpointAddress; struct { uint8_t xfer:2, rest:6; } bmAttributes; uint16_t wMaxPacketSize; uint8_t bInterval; } tusb_desc_endpoint_t;
typedef struct { unsigned unused; } tusb_control_request_t;
typedef enum { XFER_RESULT_SUCCESS, XFER_RESULT_FAILED } xfer_result_t;
uint16_t tu_edpt_packet_size(const tusb_desc_endpoint_t *);
bool usbd_edpt_open(uint8_t,const tusb_desc_endpoint_t *);
bool usbd_edpt_xfer(uint8_t,uint8_t,uint8_t *,uint16_t);
uint64_t time_us_64(void);
void vTaskDelay(unsigned);
#endif
