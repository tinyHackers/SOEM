/*
 * This software is dual-licensed under GPLv3 and a commercial
 * license. See the file LICENSE.md distributed with this software for
 * full license information.
 */

#include <string.h>
#include "lwip/pbuf.h"
#include "lwip/netif.h"
#include "nicdrv.h"
#include "osal.h"

void ec_setupheader(void *p)
{
   ec_etherheadert *hp = (ec_etherheadert *)p;
   hp->sa0 = oshw_htons(priMAC[0]);
   hp->sa1 = oshw_htons(priMAC[1]);
   hp->sa2 = oshw_htons(priMAC[2]);
   hp->da0 = oshw_htons(0xffff);
   hp->da1 = oshw_htons(0xffff);
   hp->da2 = oshw_htons(0xffff);
   hp->etype = oshw_htons(ETH_P_ECAT);
}

int ecx_setupnic(ecx_portt *port, const char *ifname, int secondary)
{
   (void)secondary;
   port->netif = netif_find(ifname);
   return port->netif != NULL;
}

int ecx_closenic(ecx_portt *port)
{
   port->netif = NULL;
   return 0;
}

void ecx_setbufstat(ecx_portt *port, uint8 idx, int bufstat)
{
   (*port->rxbufstat)[idx] = bufstat;
}

uint8 ecx_getindex(ecx_portt *port)
{
   port->lastidx = (port->lastidx + 1) % EC_MAXBUF;
   return port->lastidx;
}

int ecx_outframe(ecx_portt *port, uint8 idx, int sock)
{
   (void)sock;
   struct pbuf *p = pbuf_alloc(PBUF_RAW_TX, port->txbuflength[idx], PBUF_POOL);
   if (!p)
      return 0;
   pbuf_take(p, port->txbuf[idx], port->txbuflength[idx]);
   if (port->netif->linkoutput)
      port->netif->linkoutput(port->netif, p);
   pbuf_free(p);
   return 1;
}

int ecx_outframe_red(ecx_portt *port, uint8 idx)
{
   return ecx_outframe(port, idx, 0);
}

int ecx_waitinframe(ecx_portt *port, uint8 idx, int timeout)
{
   (void)timeout;
   return ecx_inframe(port, idx, 0);
}

int ecx_srconfirm(ecx_portt *port, uint8 idx, int timeout)
{
   return ecx_waitinframe(port, idx, timeout);
}

int ecx_inframe(ecx_portt *port, uint8 idx, int stacknumber)
{
   (void)stacknumber;
   if (!port->netif)
      return 0;
   /* Receiving frames must be integrated with the network driver. */
   return 0;
}
