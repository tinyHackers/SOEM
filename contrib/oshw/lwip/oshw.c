/*
 * This software is dual-licensed under GPLv3 and a commercial
 * license. See the file LICENSE.md distributed with this software for
 * full license information.
 */

#include <string.h>
#include "lwip/def.h"
#include "lwip/netif.h"
#include "oshw.h"

uint16 oshw_htons(uint16 hostshort)
{
   return lwip_htons(hostshort);
}

uint16 oshw_ntohs(uint16 networkshort)
{
   return lwip_ntohs(networkshort);
}

ec_adaptert *oshw_find_adapters(void)
{
   struct netif *netif_iter;
   ec_adaptert *head = NULL;
   ec_adaptert *tail = NULL;

   for (netif_iter = netif_list; netif_iter != NULL; netif_iter = netif_iter->next)
   {
      ec_adaptert *adapter = (ec_adaptert *)malloc(sizeof(ec_adaptert));
      if (!adapter)
         break;
      memset(adapter, 0, sizeof(ec_adaptert));
      snprintf(adapter->name, EC_MAXLEN_ADAPTERNAME, "%c%c", netif_iter->name[0], netif_iter->name[1]);
      strncpy(adapter->desc, netif_iter->hwaddr_len ? "lwIP" : "", EC_MAXLEN_ADAPTERNAME - 1);
      if (tail)
      {
         tail->next = adapter;
      }
      else
      {
         head = adapter;
      }
      tail = adapter;
   }

   return head;
}

void oshw_free_adapters(ec_adaptert *adapter)
{
   ec_adaptert *next;
   while (adapter)
   {
     next = adapter->next;
     free(adapter);
     adapter = next;
   }
}
