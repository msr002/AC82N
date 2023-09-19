#include "system/includes.h"
#include "uart_v2.h"
#include "malloc.h"

static void uart_irq_func(int uart_num, enum uart_event event)
{
    if (event & UART_EVENT_TX_DONE) {
        printf("uart[%d] tx done\n", uart_num);
    }

    if (event & UART_EVENT_RX_DATA) {
        printf("uart[%d] rx data\n", uart_num);
    }

    if (event & UART_EVENT_RX_FIFO_OVF) {
        printf("uart[%d] rx fifo ovf\n", uart_num);
    }
}

struct uart_frame {
    u16 crc;
    u16 length;
    u8 data[0];
};
struct uart_frame *frame_ptr;
void *uart_rx_ptr;
void uart_sync_demo_start(void)
{
    struct uart_config config = {
        .baud_rate = 1000000,
        .tx_pin = IO_PORTC_08,
        .rx_pin = IO_PORTC_09,
        .parity = UART_PARITY_DISABLE,
    };

    uart_rx_ptr = malloc(128);
    frame_ptr = (struct uart_frame *)malloc(64);
    printf("uart_rx_ptr:%d\n", uart_rx_ptr);
    printf("frame_ptr:%d\n", frame_ptr);

    struct uart_dma_config dma = {
        .rx_timeout_thresh = 100,
        .frame_size = 32,
        .event_mask = UART_EVENT_RX_DATA | UART_EVENT_RX_FIFO_OVF,
        .irq_callback = uart_irq_func,
        .rx_cbuffer = uart_rx_ptr,
        .rx_cbuffer_size = 128,
    };

    int r = uart_init(1, &config);
    if (r < 0) {
        printf("init error %d", r);
    }
    uart_dma_init(1, &dma);
}

void uart_sync_demo_run(void)
{
    int r;
    if (frame_ptr) {
        r = uart_recv_blocking(1, frame_ptr, 64, 10);
        r = uart_send_blocking(1, frame_ptr, r, 20);
        if (r) {
            printf_buf((u8 *)frame_ptr, r);
        }
    }
}

void uart_sync_demo_stop(void)
{
    free(frame_ptr);
    free(uart_rx_ptr);
    uart_deinit(1);
    frame_ptr = NULL;
    uart_rx_ptr = NULL;
}



