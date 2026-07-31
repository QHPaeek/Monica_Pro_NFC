/*
 * dfu_jump.c
 *
 *  Created on: Jul 31, 2026
 *      Author: Qinh
 *
 *  STM32F446: System Bootloader at 0x1FFF0000
 */
#include "stm32f4xx.h"
#include "stm32f4xx_hal.h"
#include "usbd_cdc_acm_if.h"

#define BOOTLOADER_ADDRESS  0x1FFF0000  /* STM32F446 System Memory */
#define BOOTLOADER_ADDR     0x1FFF0000UL
/* ---- 外设句柄，与实际项目一致 ---- */
extern USBD_HandleTypeDef  hUsbDevice;
extern PCD_HandleTypeDef   hpcd_USB_OTG_FS;
extern UART_HandleTypeDef  huart1;
extern UART_HandleTypeDef  huart2;
extern SPI_HandleTypeDef   hspi1;
extern SPI_HandleTypeDef   hspi3;
extern TIM_HandleTypeDef   htim2;
extern TIM_HandleTypeDef   htim4;
extern TIM_HandleTypeDef   htim11;
extern DMA_HandleTypeDef   hdma_spi3_tx;
extern DMA_HandleTypeDef   hdma_usart2_rx;
extern DMA_HandleTypeDef   hdma_usart2_tx;
extern DMA_HandleTypeDef   hdma_tim4_ch1;
/* ----------------------------------- */

__attribute__((naked)) static void dfu_jump(uint32_t boot_addr)
{
    __asm volatile (
        "ldr sp, [r0, #0]  \n"     /* MSP = Bootloader 栈顶   */
        "ldr pc, [r0, #4]  \n"     /* PC  = Bootloader 复位入口 */
    );
}


void Jump_To_DFU_Bootloader(void)
{
    uint32_t i;

    /* 0.（仅 APP 用过 USB 时）软断开，让主机先看到拔出 */
    RCC->AHB2ENR |= RCC_AHB2ENR_OTGFSEN;
    ((USB_OTG_DeviceTypeDef *)(USB_OTG_FS_PERIPH_BASE + 0x800UL))->DCTL |= USB_OTG_DCTL_SDIS;
    HAL_Delay(100);

    /* 1. 关全局中断（清理过程用），时钟恢复默认 */
    __disable_irq();
    HAL_RCC_DeInit();

    /* 2. 停 SysTick */
    SysTick->CTRL = 0;
    SysTick->LOAD = 0;
    SysTick->VAL  = 0;

    /* 3. 关 USB 时钟并复位 USB 外设（不要给 Bootloader 留任何残留） */
    RCC->AHB2ENR  &= ~RCC_AHB2ENR_OTGFSEN;
    RCC->AHB2RSTR |=  RCC_AHB2RSTR_OTGFSRST;
    __NOP();
    RCC->AHB2RSTR &= ~RCC_AHB2RSTR_OTGFSRST;

    /* 4. 清全部 NVIC 中断（F446 需 8 组） */
    for (i = 0; i < 8; i++) {
        NVIC->ICER[i] = 0xFFFFFFFF;
        NVIC->ICPR[i] = 0xFFFFFFFF;
    }

    /* 5. ★恢复全局中断★（ROM 依赖复位默认 PRIMASK=0） */
    __enable_irq();

    /* 6. ★F446：不重映射、不改 VTOR★，直接汇编跳转 */
    dfu_jump(BOOTLOADER_ADDR);

    while (1) { }
}
