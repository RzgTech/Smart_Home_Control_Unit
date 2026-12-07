#include "network_interface.h"

#include "lwip/netif.h"
#include "lwip/tcpip.h"
#include "lwip/ip4_addr.h"
#include "lwip/pbuf.h"
#include "lwip/etharp.h"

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
    LWIP_UNUSED_ARG(p);
    LWIP_UNUSED_ARG(netif);

    pbuf_free(p);

    return ERR_OK;
}

static void register_test_netif(void *arg)
{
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
        return;
    }

    /* Set as default network interface */
    netif_set_default(&test_netif);

    /* Bring interface up */
    netif_set_up(&test_netif);
}

void network_interface_init(void)
{
    err_t err;

    err = tcpip_callback(register_test_netif, NULL);

    if (err != ERR_OK)
    {
        /* Failed to enqueue registration callback */
        return;
    }
}
