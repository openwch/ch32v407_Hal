/********************************** (C) COPYRIGHT *******************************
* File Name          : ModuleConfig.c
* Author             : WCH
* Version            : V1.0.0
* Date               : 2026/09/15
* Description        : Module configuration related functions.
*********************************************************************************
* Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
* Attention: This software (modified or not) and binary are used for
* microcontroller manufactured by Nanjing Qinheng Microelectronics.
*******************************************************************************/
#include <stdio.h>
#include <string.h>

#include "ModuleConfig.h"
#include "wchnet.h"

/*********************************************************************
 * @fn      CFG_ERASE
 *
 * @brief   Erase Data-Flash
 *
 * @param   Page_Address - the address of the page being erased.
 *          Length - erased data length, rounded up to 4KB.
 *
 * @return  none
 */
void CFG_ERASE(uint32_t Page_Address, uint32_t Length)
{
  FLASH_EraseInitTypeDef eraseConfig;
  uint32_t pageError = 0xFFFFFFFFU;
  uint32_t pageCount = (Length + FLASH_SECTOR_SIZE - 1U) / FLASH_SECTOR_SIZE;

  if (pageCount == 0U)
  {
    pageCount = 1U;
  }

  (void)HAL_FLASH_Unlock();
  eraseConfig.TypeErase = FLASH_TYPEERASE_SECTORS;
  eraseConfig.Banks = 0U;
  eraseConfig.PageAddress = Page_Address;
  eraseConfig.NbPages = pageCount;
  (void)HAL_FLASHEx_Erase(&eraseConfig, &pageError);
  (void)HAL_FLASH_Lock();
}

/*********************************************************************
 * @fn      CFG_WRITE
 *
 * @brief   write Data-Flash data block
 *
 * @param   StartAddr - the address of the block being written.
 *          Buffer - data buff
 *          Length - written data length
 *
 * @return  HAL status
 */
HAL_StatusTypeDef CFG_WRITE(uint32_t StartAddr, const uint8_t *Buffer, uint32_t Length)
{
  uint32_t address = StartAddr;
  uint32_t data = 0U;
  uint32_t index = 0U;
  HAL_StatusTypeDef status = HAL_OK;

  (void)HAL_FLASH_Unlock();
  while ((address < (StartAddr + Length)) && (status == HAL_OK))
  {
    data = 0U;
    for (index = 0U; (index < 4U) && ((address + index) < (StartAddr + Length)); index++)
    {
      data |= (uint32_t)Buffer[(address - StartAddr) + index] << (8U * index);
    }

    status = HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, address, data);
    address += 4U;
  }
  (void)HAL_FLASH_Lock();
  return status;
}

/*********************************************************************
 * @fn      CFG_READ
 *
 * @brief   read Data-Flash data block
 *
 * @param   StartAddr - the address of the page being read.
 *          Buffer - data buff
 *          Length - read data length
 *
 * @return  none
 */
void CFG_READ(uint32_t StartAddr, uint8_t *Buffer, uint32_t Length)
{
  uint32_t address = StartAddr;
  uint32_t *p_buff = (uint32_t *)Buffer;

  while (address < (StartAddr + Length))
  {
    *p_buff = *(uint32_t *)address;
    address += 4U;
    p_buff++;
  }
}

/*********************************************************************
 * @fn      ParseConfigbuf
 *
 * @brief   Parse Configuration command
 *
 * @param   buf    - data buff.
 *          buflen - number of valid bytes in buf (length actually received)
 *          sockid - socket the datagram arrived on, used for the answer
 *
 * @return  0 - the datagram has been handled, nothing else to do.
 *          1 - the new configuration is in effect, the main loop has to
 *              reset the module so that it is taken into account.
 */
uint8_t ParseConfigbuf(uint8_t *buf, uint32_t buflen, uint8_t sockid)
{
  uint16_t i;
  uint32_t len;
  int n;
  pnet_comm net = (pnet_comm)buf;
  char name[sizeof(CFG->module_name) + 1];

  if ((buf == NULL) || (buflen < sizeof(net_comm)))
  {
    return 0U;
  }

  i = (uint16_t)memcmp(net->flag, NET_MODULE_FLAG, sizeof(NET_MODULE_FLAG));
  if (i != 0U)
  {
    return 0U;
  }

  switch (net->cmd)
  {
    case NET_MODULE_CMD_SEARCH:
      (void)memcpy(net->id, MACAddr, 6U);
      net->cmd = NET_MODULE_ACK_SEARCH;
      (void)memcpy(name, CFG->module_name, sizeof(CFG->module_name));
      name[sizeof(CFG->module_name)] = '\0';

      n = snprintf((char *)net->dat, sizeof(net->dat), "%d.%d.%d.%d",
                   (int)CFG->src_ip[0], (int)CFG->src_ip[1],
                   (int)CFG->src_ip[2], (int)CFG->src_ip[3]);
      if ((n < 0) || ((uint32_t)n + 1U >= sizeof(net->dat)))
      {
        return 0U;
      }
      net->len = (uint8_t)n;
      n = snprintf((char *)&net->dat[net->len + 1U],
                   sizeof(net->dat) - net->len - 1U, "%s", name);
      if (n < 0)
      {
        return 0U;
      }
      net->len = (uint8_t)(net->len + n + 1);
      len = sizeof(net_comm);
      (void)WCHNET_SocketUdpSendTo(sockid, buf, &len, brocastIp, brocastPort);
      (void)printf("**********CMD_SEARCH**********\r\n");
      return 0U;

    case NET_MODULE_CMD_SET:
      i = (uint16_t)memcmp(net->id, MACAddr, 6U);
      if (i != 0U)
      {
        return 0U;
      }
      net->cmd = NET_MODULE_ACK_SET;
      net->len = 0U;
      (void)memcpy(Configbuf, net->dat, MODULE_CFG_LEN);
      CFG->cfg_flag[0] = checkcode1;
      CFG->cfg_flag[1] = checkcode2;
      CFG_ERASE(PAGE_WRITE_START_ADDR, FLASH_SECTOR_SIZE);
      if (CFG_WRITE(PAGE_WRITE_START_ADDR, Configbuf, MODULE_CFG_LEN) != HAL_OK)
      {
        (void)printf("write module cfg failed\r\n");
      }
      len = sizeof(net_comm);
      (void)WCHNET_SocketUdpSendTo(sockid, buf, &len, brocastIp, brocastPort);
      (void)printf("**********CMD_SET*************\r\n");
      return 1U;

    case NET_MODULE_CMD_GET:
      i = (uint16_t)memcmp(net->id, MACAddr, 6U);
      if (i != 0U)
      {
        return 0U;
      }
      net->cmd = NET_MODULE_ACK_GET;
      /* When returning the configuration information to the host computer,
         remove the last two bytes of the verification code. */
      net->len = (MODULE_CFG_LEN - 2U);
      (void)memcpy(net->dat, Configbuf, (MODULE_CFG_LEN - 2U));
      len = sizeof(net_comm);
      (void)WCHNET_SocketUdpSendTo(sockid, buf, &len, brocastIp, brocastPort);
      (void)printf("************CMD_GET***********\r\n");
      return 0U;

    case NET_MODULE_CMD_RESET:
      i = (uint16_t)memcmp(net->id, MACAddr, 6U);
      if (i != 0U)
      {
        return 0U;
      }
      CFG_ERASE(PAGE_WRITE_START_ADDR, FLASH_SECTOR_SIZE);
      if (CFG_WRITE(PAGE_WRITE_START_ADDR, Default_cfg, MODULE_CFG_LEN) != HAL_OK)
      {
        (void)printf("restore module cfg failed\r\n");
      }
      net->cmd = NET_MODULE_ACK_RESET;
      len = sizeof(net_comm);
      (void)WCHNET_SocketUdpSendTo(sockid, buf, &len, brocastIp, brocastPort);
      (void)printf("**********CMD_RESET***********\r\n");
      return 1U;

    default:
      return 0U;
  }
}
