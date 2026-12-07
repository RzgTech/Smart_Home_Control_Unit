#include "network_interface.h"

#include "lwip/netif.h"
#include "lwip/tcpip.h"
#include "lwip/ip4_addr.h"
#include "lwip/pbuf.h"
#include "lwip/etharp.h"
#include "FreeRTOS.h"
#include "semphr.h"

typedef struct
{
    SemaphoreHandle_t semaphore;
    err_t result;

} netif_init_context_t;

static struct netif test_netif;

static err_t test_netif_linkoutput(struct netif *netif, struct pbuf *p)
{
    /* Packet transmission not implemented yet */
    LWIP_UNUSED_ARG(netif);
    LWIP_UNUSED_ARG(p);

    return ERR_IF;
}

static err_t test_netif_init(struct netif *netif)
{
    /* Interface name */
    netif->name[0] = 't';
    netif->name[1] = '0';

    /* Maximum Transmission Unit */
    netif->mtu = 1500;

    /* Hardware address length */
    netif->hwaddr_len = 6;

    /* Placeholder MAC address */
    netif->hwaddr[0] = 0x02;
    netif->hwaddr[1] = 0x00;
    netif->hwaddr[2] = 0x00;
    netif->hwaddr[3] = 0x00;
    netif->hwaddr[4] = 0x00;
    netif->hwaddr[5] = 0x01;

    /* Interface capabilities */
    netif->flags = NETIF_FLAG_BROADCAST |
                   NETIF_FLAG_ETHARP |
                   NETIF_FLAG_LINK_UP;

    /* IPv4 output function */
    netif->output = etharp_output;
    /* Link-layer output function */
    netif->linkoutput = test_netif_linkoutput;

    return ERR_OK;
}

static err_t test_netif_input(struct pbuf *p, struct netif *netif)
{
    /* No packet reception implemented yet */
    LWIP_UNUSED_ARG(netif);

    pbuf_free(p);

    return ERR_OK;
}

static void register_test_netif(void *arg)
{
    netif_init_context_t *context = (netif_init_context_t *)arg;

    ip4_addr_t ipaddr;
    ip4_addr_t netmask;
    ip4_addr_t gateway;

    /* Configure IPv4 parameters */
    IP4_ADDR(&ipaddr, 192, 168, 1, 100);
    IP4_ADDR(&netmask, 255, 255, 255, 0);
    IP4_ADDR(&gateway, 192, 168, 1, 1);

    /* Register network interface */
    if (netif_add(&test_netif,
                  &ipaddr,
                  &netmask,
                  &gateway,
                  NULL,
                  test_netif_init,
                  test_netif_input) == NULL)
    {
        /* Registration failed */
        context->result = ERR_IF;
    }
    else
    {
        netif_set_default(&test_netif);
        netif_set_up(&test_netif);
        context->result = ERR_OK;
    }

        /* Notify the network initialization task */
    xSemaphoreGive(context->semaphore);

}

err_t network_interface_init(void)
{
    netif_init_context_t context;
    /* Create binary semaphore */
    context.semaphore = xSemaphoreCreateBinary();
    if (context.semaphore == NULL)
    {
        return ERR_MEM;
    }
    context.result = ERR_IF;
    
    /* Schedule interface registration */
    err_t err = tcpip_callback(register_test_netif, &context);
    if (err != ERR_OK)
    {
        vSemaphoreDelete(context.semaphore);
        return err;
    }

    /* Wait until TCP/IP thread completes registration */
    if (xSemaphoreTake(context.semaphore, portMAX_DELAY) != pdTRUE)
    {
        vSemaphoreDelete(context.semaphore);
        return ERR_TIMEOUT;
    }

    /* Retrieve registration result */
    err = context.result;

    /* Release semaphore resources */
    vSemaphoreDelete(context.semaphore);

    return err;
}
