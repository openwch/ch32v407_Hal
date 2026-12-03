/**
  ******************************************************************************
  * @file    CH390_eth_driver.c
  * @brief   CH390 second network-port driver.
  ******************************************************************************
  * @attention
  *
  * CH390 transfers are byte-oriented on SPI1. The data phase uses an LL byte
  * loop so that the command protocol stays unchanged and DMA ownership remains
  * with the Ethernet MAC.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "CH390.h"
#include "CH390_Interface.h"
#include "net_config.h"
#include "wchnet.h"
#include "eth_driver.h"

/* Private define ------------------------------------------------------------*/

static void PHY_LinkProcess(void);

/* Private variables ---------------------------------------------------------*/
uint8_t link_is_valid;
uint8_t link_process_step;
uint8_t phy_link_up;
uint8_t accelerate_link_step;
extern volatile uint32_t LocalTime;
volatile uint32_t TaskExecutionTime;

/**
  * @brief  Handle CH390 interrupt events.
  * @retval None
  */
void ch390_int_handler(void)
{
    uint8_t int_status = ch390_get_int_status();
    // Link status changed
    if (int_status & ISR_LNKCHG)
    {
        uint16_t phy_stat = 0;
        HAL_Delay(65);
        if (ch390_get_link_status())
        {
            phy_stat |= PHY_LINK_SUCCESS;
            phy_link_up = 1; 
        }
        else
        {
            phy_stat &= ~PHY_LINK_SUCCESS;
            phy_link_up = 0;
            link_is_valid = 0;
            accelerate_link_step = 0;
        }
        WCHNET_PhyStatus( phy_stat, NETIF1_INDEX);
        ch390_write_reg(CH390_ISR, ISR_LNKCHG);
    }

    if (int_status & ISR_ROS)
    {
        /* Receive overflow */
    }

    if (int_status & ISR_ROO)
    {
        /* Overflow counter overflow */
    }

    if (int_status & ISR_PR)
    {
        /* Packet received */
    }
}

void phy_check_link_vaild(void)
{
    static uint32_t check_link_valid_time = 0;
    static uint32_t check_time = 0;
    uint16_t phy_reg, phy_bcr;

    if(link_is_valid == 0)
    {
        // 20ms check interval
    	if(LocalTime - check_link_valid_time < 20) return;

        phy_bcr = ch390_read_phy(CH390_PHY_BMCR);
        if((phy_bcr & (1<<13)) == 0)   //Do nothing if Link mode is 10M.
        {
        	link_is_valid = 1;
        	check_time = 0;
            return;
        }
        ch390_write_phy(CH390_PHY_PAGE_SEL, 0);
        phy_reg = ch390_read_phy(0x10);
        if((phy_reg & (1<<9)) == 0)
        {
        	check_time++;
            if(check_time >= 5)
            {
            	check_time = 0;
                phy_link_up = 0;
                ch390_write_phy(CH390_PHY_BMCR, 0x8000); // reset phy
            }
        }
        else {
            check_time = 0;
        }
		check_link_valid_time = LocalTime;
    }
}

/**
 * @name phy_check_pn
 * @brief check PHY PN polarity
 */
void phy_check_pn(uint16_t time)
{
    static uint32_t check_pn_time = 0;
    uint16_t phy_stat;

    if(LocalTime - check_pn_time < time) return;

    ch390_write_phy(CH390_PHY_PAGE_SEL, 0);
    phy_stat = ch390_read_phy(0x10);
    if(phy_stat & (1<<12))
    {
        if(link_process_step == 0)
        {
            link_process_step = 1;
        } else{
            link_process_step = 0;
            phy_stat = ch390_read_phy(CH390_PHY_ANER);
            if((time == 200) || ((phy_stat & 1) == 0))
            {
                phy_stat = ch390_read_phy(0x1B);
                phy_stat |= 1<<15;
                ch390_write_phy(0x1B, phy_stat);
            }
        }
    } else {
        link_process_step = 0;
    }
    check_pn_time = LocalTime;
}

void phy_accelerate_link(void)
{
	static uint32_t accelerate_link_time = 0;
    uint16_t phy_reg;

    switch(accelerate_link_step)
    {
        case 0:
        	accelerate_link_step = 1;
        	accelerate_link_time = LocalTime;
            //power down
            phy_reg = ch390_read_phy(CH390_PHY_BMCR);
            phy_reg |= (1<<11);
            ch390_write_phy(CH390_PHY_BMCR, phy_reg);
            //decrease Link Time
            ch390_write_phy(CH390_PHY_PAGE_SEL, 0);
            ch390_write_phy(0x13, 0x4);
            break;

        case 1:
            if(LocalTime - accelerate_link_time > 1200)
            {
            	accelerate_link_step = 2;
                // power up
                phy_reg = ch390_read_phy(CH390_PHY_BMCR);
                phy_reg &= ~(1<<11);
                ch390_write_phy(CH390_PHY_BMCR, phy_reg);
            }
            break;

        case 2:
            ch390_write_phy(CH390_PHY_PAGE_SEL, 99);
            phy_reg = ch390_read_phy(0x19);
            if((phy_reg & 0xf) == 2)
            {
            	accelerate_link_step = 3;
                ch390_write_phy(CH390_PHY_PAGE_SEL, 0);
                ch390_write_phy(0x13, 0x0);
            }
            break;

        default:
            break;
    }
}

static void PHY_LinkProcess(void)
{
    uint16_t phy_reg;

    if(LocalTime - TaskExecutionTime > 20)
    {
        ch390_write_phy(CH390_PHY_PAGE_SEL, 0);
        phy_reg = ch390_read_phy(16);
        if(phy_reg == 0) return;

        phy_link_up = ch390_get_link_status();
        if(phy_link_up)
        {
            phy_check_link_vaild();
        }
        else
        {
            phy_reg = ch390_read_phy(CH390_PHY_BMCR);
            if(phy_reg & (1<<12)) //auto-negotiation is enabled
            {
                phy_check_pn(300);
                phy_accelerate_link();
            }
            else if((phy_reg & (1<<13)) == 0) // Force 10M
            {
                phy_check_pn(200);
            }
        }
        TaskExecutionTime = LocalTime;
    }

}


/**
  * @brief  Initialize the CH390 task and its second network interface.
  * @param  mac_addr: six-byte MAC address.
  * @retval None
  */
void CH390TaskInit(uint8_t *mac_addr)
{
  ch390_gpio_init();
  ch390_spi_init();
  ch390_hardware_reset();
  HAL_Delay(10U);
  ch390_get_mac(mac_addr);
  ch390_default_config();
}

/**
  * @brief  Run one CH390 polling iteration.
  * @retval None
  */
void CH390Task(void)
{
  if (ch390_get_int_pin() != 0U)
  {
    ch390_int_handler();
  }
  PHY_LinkProcess();

  if ((ch390_read_reg(CH390_NSR) & NSR_RXRDY) != 0U)
  {
    WCHNET_NetInput(NETIF1_INDEX);
  }
}

/**
  * @brief  Send an Ethernet frame through CH390.
  * @param  len: frame length.
  * @param  pBuff: WCHNET pbuf chain.
  * @retval ETH_SUCCESS.
  */
uint32_t CH390TxData(uint16_t len, uint32_t *pBuff)
{
  struct list *q;

  (void)len;

  for (q = (struct list *)pBuff; q != NULL; q = q->next)
  {
    ch390_write_mem(q->payload, (int)q->len);
  }

  while ((ch390_read_reg(CH390_TCR) & TCR_TXREQ) != 0U)
  {
  }
  ch390_write_reg(CH390_TXPLL, (uint8_t)(((struct list *)pBuff)->tot_len & 0xFFU));
  ch390_write_reg(CH390_TXPLH, (uint8_t)((((struct list *)pBuff)->tot_len >> 8U) & 0xFFU));
  ch390_send_request();
  return ETH_SUCCESS;
}
