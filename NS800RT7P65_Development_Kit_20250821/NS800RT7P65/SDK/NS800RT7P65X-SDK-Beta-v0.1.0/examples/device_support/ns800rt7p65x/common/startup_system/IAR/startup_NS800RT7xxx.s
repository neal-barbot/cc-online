;********************************************************************************
;* @File Name          : startup_NS800RT7xxx.s
;* @author             : MCD Application Team
;* @Description        : NS800RT7xxx devices vector table for IAR toolchain. 
;*                      This module performs:
;*                      - Set the initial SP
;*                      - Set the initial PC == Reset_Handler
;*                      - Set the vector table entries with the exceptions ISR address
;*                      - Branches to __main in the C library (which eventually
;*                        calls main()).
;*                      After Reset the Cortex-M processor is in Thread mode,
;*                      priority is Privileged, and the Stack is set to Main.
;* <<< Use Configuration Wizard in Context Menu >>>
;******************************************************************************
;* @attention
;*
;* Copyright (c) 2025 Novosense Limited.
;* All rights reserved.
;*
;* This software is licensed under terms that can be found in the LICENSE file
;* in the root directory of this software component.
;* If no LICENSE file comes with this software, it is provided AS-IS.
;*
;*******************************************************************************

; Amount of memory (in bytes) allocated for Stack
; Tailor this value to your application needs
; <h> Stack Configuration
;   <o> Stack Size (in Bytes) <0x0-0xFFFFFFFF:8>
; </h>

        MODULE  ?cstartup

        ;; Forward declaration of sections.
        SECTION CSTACK:DATA:NOROOT(3)

        SECTION .intvec:CODE:NOROOT(2)

        EXTERN  __iar_program_start
        EXTERN  SystemInit
        PUBLIC  __vector_table


        DATA
__vector_table
                DCD     sfe(CSTACK)                    ;< Top of Stack
                DCD     Reset_Handler                  ;< -15 Reset Handler
                DCD     NMI_Handler                    ;< -14 NMI Handler
                DCD     HardFault_Handler              ;< -13 Hard Fault Handler
                DCD     MemManage_Handler              ;< -12 MPU Fault Handler
                DCD     BusFault_Handler               ;< -11 Bus Fault Handler
                DCD     UsageFault_Handler             ;< -10 Usage Fault Handler
                DCD     0                              ;< -9 Reserved
                DCD     0                              ;< -8 Reserved
                DCD     0                              ;< -7 Reserved
                DCD     0                              ;< -6 Reserved
                DCD     SVC_Handler                    ;< -5 SVCall Handler
                DCD     DebugMon_Handler               ;< -4 Debug Monitor Handler
                DCD     0                              ;< -3 Reserved
                DCD     PendSV_Handler                 ;< -2 PendSV Handler
                DCD     SysTick_Handler                ;< -1 SysTick Handler


                ; External Interrupts
                DCD    WWDG_IRQHandler                 ;< 0   WWDG_IRQn
                DCD    IWDG1_IRQHandler                ;< 1   IWDG1_IRQn
                DCD    IWDG2_IRQHandler                ;< 2   IWDG2_IRQn
                DCD    LVD_IRQHandler                  ;< 3   LVD_IRQn
                DCD    FLASH_IRQHandler                ;< 4   FLASH_IRQn
                DCD    FLASH_ECCERR_IRQHandler         ;< 5   FLASH_ECCERR_IRQn
                DCD    RAM_ECCERR_IRQHandler           ;< 6   RAM_ECCERR_IRQn
                DCD    RCC_IRQHandler                  ;< 7   RCC_IRQn
                DCD    EXTI3_0_IRQHandler              ;< 8   EXTI3_0_IRQn
                DCD    EXTI7_4_IRQHandler              ;< 9   EXTI7_4_IRQn
                DCD    EXTI11_8_IRQHandler             ;< 10  EXTI11_8_IRQn
                DCD    EXTI15_12_IRQHandler            ;< 11  EXTI15_12_IRQn
                DCD    EXTI_CMP_IRQHandler             ;< 12  EXTI_CMP_IRQn
                DCD    EXTI_XINT2_1_IRQHandler         ;< 13  EXTI_XINT2_1_IRQn
                DCD    EXTI_XINT5_3_IRQHandler         ;< 14  EXTI_XINT5_3_IRQn
                DCD    EDMA1_CH0_IRQHandler            ;< 15  EDMA1_CH0_IRQn
                DCD    EDMA1_CH1_IRQHandler            ;< 16  EDMA1_CH1_IRQn
                DCD    EDMA1_CH2_IRQHandler            ;< 17  EDMA1_CH2_IRQn
                DCD    EDMA1_CH3_IRQHandler            ;< 18  EDMA1_CH3_IRQn
                DCD    EDMA1_CH4_IRQHandler            ;< 19  EDMA1_CH4_IRQn
                DCD    EDMA1_CH5_IRQHandler            ;< 20  EDMA1_CH5_IRQn
                DCD    EDMA1_CH6_IRQHandler            ;< 21  EDMA1_CH6_IRQn
                DCD    EDMA1_CH7_IRQHandler            ;< 22  EDMA1_CH7_IRQn
                DCD    EDMA1_CH8_IRQHandler            ;< 23  EDMA1_CH8_IRQn
                DCD    EDMA1_CH9_IRQHandler            ;< 24  EDMA1_CH9_IRQn
                DCD    EDMA1_CH10_IRQHandler           ;< 25  EDMA1_CH10_IRQn
                DCD    EDMA1_CH11_IRQHandler           ;< 26  EDMA1_CH11_IRQn
                DCD    EDMA1_CH12_IRQHandler           ;< 27  EDMA1_CH12_IRQn
                DCD    EDMA1_CH13_IRQHandler           ;< 28  EDMA1_CH13_IRQn
                DCD    EDMA1_CH14_IRQHandler           ;< 29  EDMA1_CH14_IRQn
                DCD    EDMA1_CH15_IRQHandler           ;< 30  EDMA1_CH15_IRQn
                DCD    EDMA1_CH16_IRQHandler           ;< 31  EDMA1_CH16_IRQn
                DCD    EDMA1_CH17_IRQHandler           ;< 32  EDMA1_CH17_IRQn
                DCD    EDMA1_CH18_IRQHandler           ;< 33  EDMA1_CH18_IRQn
                DCD    EDMA1_CH19_IRQHandler           ;< 34  EDMA1_CH19_IRQn
                DCD    EDMA1_CH20_IRQHandler           ;< 35  EDMA1_CH20_IRQn
                DCD    EDMA1_CH21_IRQHandler           ;< 36  EDMA1_CH21_IRQn
                DCD    EDMA1_CH22_IRQHandler           ;< 37  EDMA1_CH22_IRQn
                DCD    EDMA1_CH23_IRQHandler           ;< 38  EDMA1_CH23_IRQn
                DCD    EDMA1_CH24_IRQHandler           ;< 39  EDMA1_CH24_IRQn
                DCD    EDMA1_CH25_IRQHandler           ;< 40  EDMA1_CH25_IRQn
                DCD    EDMA1_CH26_IRQHandler           ;< 41  EDMA1_CH26_IRQn
                DCD    EDMA1_CH27_IRQHandler           ;< 42  EDMA1_CH27_IRQn
                DCD    EDMA1_CH28_IRQHandler           ;< 43  EDMA1_CH28_IRQn
                DCD    EDMA1_CH29_IRQHandler           ;< 44  EDMA1_CH29_IRQn
                DCD    EDMA1_CH30_IRQHandler           ;< 45  EDMA1_CH30_IRQn
                DCD    EDMA1_CH31_IRQHandler           ;< 46  EDMA1_CH31_IRQn
                DCD    EDMA1_ERR_IRQHandler            ;< 47  EDMA1_ERR_IRQn
                DCD    EDMA2_CH0_IRQHandler            ;< 48  EDMA2_CH0_IRQn
                DCD    EDMA2_CH1_IRQHandler            ;< 49  EDMA2_CH1_IRQn
                DCD    EDMA2_CH2_IRQHandler            ;< 50  EDMA2_CH2_IRQn
                DCD    EDMA2_CH3_IRQHandler            ;< 51  EDMA2_CH3_IRQn
                DCD    EDMA2_CH4_IRQHandler            ;< 52  EDMA2_CH4_IRQn
                DCD    EDMA2_CH5_IRQHandler            ;< 53  EDMA2_CH5_IRQn
                DCD    EDMA2_CH6_IRQHandler            ;< 54  EDMA2_CH6_IRQn
                DCD    EDMA2_CH7_IRQHandler            ;< 55  EDMA2_CH7_IRQn
                DCD    EDMA2_CH8_IRQHandler            ;< 56  EDMA2_CH8_IRQn
                DCD    EDMA2_CH9_IRQHandler            ;< 57  EDMA2_CH9_IRQn
                DCD    EDMA2_CH10_IRQHandler           ;< 58  EDMA2_CH10_IRQn
                DCD    EDMA2_CH11_IRQHandler           ;< 59  EDMA2_CH11_IRQn
                DCD    EDMA2_CH12_IRQHandler           ;< 60  EDMA2_CH12_IRQn
                DCD    EDMA2_CH13_IRQHandler           ;< 61  EDMA2_CH13_IRQn
                DCD    EDMA2_CH14_IRQHandler           ;< 62  EDMA2_CH14_IRQn
                DCD    EDMA2_CH15_IRQHandler           ;< 63  EDMA2_CH15_IRQn
                DCD    EDMA2_CH16_IRQHandler           ;< 64  EDMA2_CH16_IRQn
                DCD    EDMA2_CH17_IRQHandler           ;< 65  EDMA2_CH17_IRQn
                DCD    EDMA2_CH18_IRQHandler           ;< 66  EDMA2_CH18_IRQn
                DCD    EDMA2_CH19_IRQHandler           ;< 67  EDMA2_CH19_IRQn
                DCD    EDMA2_CH20_IRQHandler           ;< 68  EDMA2_CH20_IRQn
                DCD    EDMA2_CH21_IRQHandler           ;< 69  EDMA2_CH21_IRQn
                DCD    EDMA2_CH22_IRQHandler           ;< 70  EDMA2_CH22_IRQn
                DCD    EDMA2_CH23_IRQHandler           ;< 71  EDMA2_CH23_IRQn
                DCD    EDMA2_CH24_IRQHandler           ;< 72  EDMA2_CH24_IRQn
                DCD    EDMA2_CH25_IRQHandler           ;< 73  EDMA2_CH25_IRQn
                DCD    EDMA2_CH26_IRQHandler           ;< 74  EDMA2_CH26_IRQn
                DCD    EDMA2_CH27_IRQHandler           ;< 75  EDMA2_CH27_IRQn
                DCD    EDMA2_CH28_IRQHandler           ;< 76  EDMA2_CH28_IRQn
                DCD    EDMA2_CH29_IRQHandler           ;< 77  EDMA2_CH29_IRQn
                DCD    EDMA2_CH30_IRQHandler           ;< 78  EDMA2_CH30_IRQn
                DCD    EDMA2_CH31_IRQHandler           ;< 79  EDMA2_CH31_IRQn
                DCD    EDMA2_ERR_IRQHandler            ;< 80  EDMA2_ERR_IRQn
                DCD    ADCA_CONV_IRQHandler            ;< 81  ADCA_CONV_IRQn
                DCD    ADCA_EVENT_IRQHandler           ;< 82  ADCA_EVENT_IRQn
                DCD    ADCB_CONV_IRQHandler            ;< 83  ADCB_CONV_IRQn
                DCD    ADCB_EVENT_IRQHandler           ;< 84  ADCB_EVENT_IRQn
                DCD    ADCC_CONV_IRQHandler            ;< 85  ADCC_CONV_IRQn
                DCD    ADCC_EVENT_IRQHandler           ;< 86  ADCC_EVENT_IRQn
                DCD    ADCD_CONV_IRQHandler            ;< 87  ADCD_CONV_IRQn
                DCD    ADCD_EVENT_IRQHandler           ;< 88  ADCD_EVENT_IRQn
                DCD    ADC_SAFE_CHK_IRQHandler         ;< 89  ADC_SAFE_CHK_IRQn
                DCD    EPWM1_TZINT_IRQHandler          ;< 90  EPWM1_TZINT_IRQn
                DCD    EPWM2_TZINT_IRQHandler          ;< 91  EPWM2_TZINT_IRQn
                DCD    EPWM3_TZINT_IRQHandler          ;< 92  EPWM3_TZINT_IRQn
                DCD    EPWM4_TZINT_IRQHandler          ;< 93  EPWM4_TZINT_IRQn
                DCD    EPWM5_TZINT_IRQHandler          ;< 94  EPWM5_TZINT_IRQn
                DCD    EPWM6_TZINT_IRQHandler          ;< 95  EPWM6_TZINT_IRQn
                DCD    EPWM7_TZINT_IRQHandler          ;< 96  EPWM7_TZINT_IRQn
                DCD    EPWM8_TZINT_IRQHandler          ;< 97  EPWM8_TZINT_IRQn
                DCD    EPWM9_TZINT_IRQHandler          ;< 98  EPWM9_TZINT_IRQn
                DCD    EPWM10_TZINT_IRQHandler         ;< 99  EPWM10_TZINT_IRQn
                DCD    EPWM11_TZINT_IRQHandler         ;< 100 EPWM11_TZINT_IRQn
                DCD    EPWM12_TZINT_IRQHandler         ;< 101 EPWM12_TZINT_IRQn
                DCD    EPWM13_TZINT_IRQHandler         ;< 102 EPWM13_TZINT_IRQn
                DCD    EPWM14_TZINT_IRQHandler         ;< 103 EPWM14_TZINT_IRQn
                DCD    EPWM15_TZINT_IRQHandler         ;< 104 EPWM15_TZINT_IRQn
                DCD    EPWM16_TZINT_IRQHandler         ;< 105 EPWM16_TZINT_IRQn
                DCD    EPWM17_TZINT_IRQHandler         ;< 106 EPWM17_TZINT_IRQn
                DCD    EPWM18_TZINT_IRQHandler         ;< 107 EPWM18_TZINT_IRQn
                DCD    EPWM1_INT_IRQHandler            ;< 108 EPWM1_INT_IRQn
                DCD    EPWM2_INT_IRQHandler            ;< 109 EPWM2_INT_IRQn
                DCD    EPWM3_INT_IRQHandler            ;< 110 EPWM3_INT_IRQn
                DCD    EPWM4_INT_IRQHandler            ;< 111 EPWM4_INT_IRQn
                DCD    EPWM5_INT_IRQHandler            ;< 112 EPWM5_INT_IRQn
                DCD    EPWM6_INT_IRQHandler            ;< 113 EPWM6_INT_IRQn
                DCD    EPWM7_INT_IRQHandler            ;< 114 EPWM7_INT_IRQn
                DCD    EPWM8_INT_IRQHandler            ;< 115 EPWM8_INT_IRQn
                DCD    EPWM9_INT_IRQHandler            ;< 116 EPWM8_INT_IRQn
                DCD    EPWM10_INT_IRQHandler           ;< 117 EPWM8_INT_IRQn
                DCD    EPWM11_INT_IRQHandler           ;< 118 EPWM1_INT_IRQn
                DCD    EPWM12_INT_IRQHandler           ;< 119 EPWM2_INT_IRQn
                DCD    EPWM13_INT_IRQHandler           ;< 120 EPWM3_INT_IRQn
                DCD    EPWM14_INT_IRQHandler           ;< 121 EPWM4_INT_IRQn
                DCD    EPWM15_INT_IRQHandler           ;< 122 EPWM5_INT_IRQn
                DCD    EPWM16_INT_IRQHandler           ;< 123 EPWM6_INT_IRQn
                DCD    EPWM17_INT_IRQHandler           ;< 124 EPWM7_INT_IRQn
                DCD    EPWM18_INT_IRQHandler           ;< 125 EPWM8_INT_IRQn
                DCD    ECAP1_IRQHandler                ;< 126 ECAP1_IRQn
                DCD    ECAP2_IRQHandler                ;< 127 ECAP2_IRQn
                DCD    ECAP3_IRQHandler                ;< 128 ECAP3_IRQn
                DCD    ECAP4_IRQHandler                ;< 129 ECAP4_IRQn
                DCD    ECAP5_IRQHandler                ;< 130 ECAP5_IRQn
                DCD    ECAP6_IRQHandler                ;< 131 ECAP6_IRQn
                DCD    ECAP7_IRQHandler                ;< 132 ECAP7_IRQn
                DCD    EQEP1_IRQHandler                ;< 133 EQEP1_IRQn
                DCD    EQEP2_IRQHandler                ;< 134 EQEP2_IRQn
                DCD    EQEP3_IRQHandler                ;< 135 EQEP3_IRQn
                DCD    EQEP4_IRQHandler                ;< 136 EQEP4_IRQn
                DCD    EQEP5_IRQHandler                ;< 137 EQEP5_IRQn
                DCD    EQEP6_IRQHandler                ;< 138 EQEP6_IRQn
                DCD    EPG_IRQHandler                  ;< 139 EPG_IRQn
                DCD    SDFM1_DR_1_IRQHandler           ;< 140 SDFM1_DR_1_IRQn
                DCD    SDFM1_DR_2_IRQHandler           ;< 141 SDFM1_DR_2_IRQn
                DCD    SDFM1_DR_3_IRQHandler           ;< 142 SDFM1_DR_3_IRQn
                DCD    SDFM1_DR_4_IRQHandler           ;< 143 SDFM1_DR_4_IRQn
                DCD    SDFM1_ERR_IRQHandler            ;< 144 SDFM1_ERR_IRQn
                DCD    SDFM2_DR_1_IRQHandler           ;< 145 SDFM2_DR_1_IRQn
                DCD    SDFM2_DR_2_IRQHandler           ;< 146 SDFM2_DR_2_IRQn
                DCD    SDFM2_DR_3_IRQHandler           ;< 147 SDFM2_DR_3_IRQn
                DCD    SDFM2_DR_4_IRQHandler           ;< 148 SDFM2_DR_4_IRQn
                DCD    SDFM2_ERR_IRQHandler            ;< 149 SDFM2_ERR_IRQn
                DCD    SDFM3_DR_1_IRQHandler           ;< 150 SDFM3_DR_1_IRQn
                DCD    SDFM3_DR_2_IRQHandler           ;< 151 SDFM3_DR_2_IRQn
                DCD    SDFM3_DR_3_IRQHandler           ;< 152 SDFM3_DR_3_IRQn
                DCD    SDFM3_DR_4_IRQHandler           ;< 153 SDFM3_DR_4_IRQn
                DCD    SDFM3_ERR_IRQHandler            ;< 154 SDFM3_ERR_IRQn
                DCD    SDFM4_DR_1_IRQHandler           ;< 155 SDFM4_DR_1_IRQn
                DCD    SDFM4_DR_2_IRQHandler           ;< 156 SDFM4_DR_2_IRQn
                DCD    SDFM4_DR_3_IRQHandler           ;< 157 SDFM4_DR_3_IRQn
                DCD    SDFM4_DR_4_IRQHandler           ;< 158 SDFM4_DR_4_IRQn
                DCD    SDFM4_ERR_IRQHandler            ;< 159 SDFM4_ERR_IRQn
                DCD    LPTIM_IRQHandler                ;< 160 LPTIM_IRQn
                DCD    CAN1_1_IRQHandler               ;< 161 CAN1_1_IRQn
                DCD    CAN1_2_IRQHandler               ;< 162 CAN1_2_IRQn
                DCD    CAN1_ECC_IRQHandler             ;< 163 CAN1_ECC_IRQn
                DCD    CAN1_WKUP_IRQHandler            ;< 164 CAN1_WKUP_IRQn
                DCD    CANFD1_1_IRQHandler             ;< 165 CANFD1_1_IRQn
                DCD    CANFD1_2_IRQHandler             ;< 166 CANFD1_2_IRQn
                DCD    CANFD1_ECC_IRQHandler           ;< 167 CANFD1_ECC_IRQn
                DCD    CANFD1_WKUP_IRQHandler          ;< 168 CANFD1_WKUP_IRQn
                DCD    CANFD2_1_IRQHandler             ;< 169 CANFD2_1_IRQn
                DCD    CANFD2_2_IRQHandler             ;< 170 CANFD2_2_IRQn
                DCD    CANFD2_ECC_IRQHandler           ;< 171 CANFD2_ECC_IRQn
                DCD    CANFD2_WKUP_IRQHandler          ;< 172 CANFD2_WKUP_IRQn
                DCD    BTIM1_IRQHandler                ;< 173 BTIM1_IRQn
                DCD    BTIM2_IRQHandler                ;< 174 BTIM2_IRQn
                DCD    STIM1_IRQHandler                ;< 175 STIM1_IRQn
                DCD    STIM2_IRQHandler                ;< 176 STIM2_IRQn
                DCD    STIM3_IRQHandler                ;< 177 STIM3_IRQn
                DCD    TIM1_IRQHandler                 ;< 178 TIM1_IRQn
                DCD    TIM2_IRQHandler                 ;< 179 TIM2_IRQn
                DCD    AWK_IRQHandler                  ;< 180 AWK_IRQn
                DCD    LIN1_IRQHandler                 ;< 181 LIN1_IRQn
                DCD    LIN2_IRQHandler                 ;< 182 LIN2_IRQn
                DCD    I2C1_MST_IRQHandler             ;< 183 I2C1_MST_IRQn
                DCD    I2C1_SLV_IRQHandler             ;< 184 I2C1_SLV_IRQn
                DCD    I2C2_MST_IRQHandler             ;< 185 I2C2_MST_IRQn
                DCD    I2C2_SLV_IRQHandler             ;< 186 I2C2_SLV_IRQn
                DCD    0                               ;< 187 Reserved
                DCD    PMBUS_IRQHandler                ;< 188 PMBUS_IRQn
                DCD    SPI1_RX_IRQHandler              ;< 189 SPI1_RX_IRQn
                DCD    SPI1_TX_IRQHandler              ;< 190 SPI1_TX_IRQn
                DCD    SPI2_RX_IRQHandler              ;< 191 SPI2_RX_IRQn
                DCD    SPI2_TX_IRQHandler              ;< 192 SPI2_TX_IRQn
                DCD    SPI3_RX_IRQHandler              ;< 193 SPI3_RX_IRQn
                DCD    SPI3_TX_IRQHandler              ;< 194 SPI3_TX_IRQn
                DCD    SPI4_RX_IRQHandler              ;< 195 SPI4_RX_IRQn
                DCD    SPI4_TX_IRQHandler              ;< 196 SPI4_TX_IRQn
                DCD    UART1_TX_IRQHandler             ;< 197 UART1_TX_IRQn
                DCD    UART1_RX_IRQHandler             ;< 198 UART1_RX_IRQn
                DCD    UART2_TX_IRQHandler             ;< 199 UART2_TX_IRQn
                DCD    UART2_RX_IRQHandler             ;< 200 UART2_RX_IRQn
                DCD    UART3_TX_IRQHandler             ;< 201 UART3_TX_IRQn
                DCD    UART3_RX_IRQHandler             ;< 202 UART3_RX_IRQn
                DCD    UART4_TX_IRQHandler             ;< 203 UART4_TX_IRQn
                DCD    UART4_RX_IRQHandler             ;< 204 UART4_RX_IRQn
                DCD    HASH_AES_IRQHandler             ;< 205 HASH_AES_IRQn
                DCD    TRNG_INT_IRQHandler             ;< 206 TRNG_INT_IRQn
                DCD    QSPI_INTR_IRQHandler            ;< 207 QSPI_INTR_IRQn
                DCD    EMATH_IRQHandler                ;< 208 EMATH_IRQn
                DCD    CLKTRIM1_IRQHandler             ;< 209 CLKTRIM1_IRQn
                DCD    CLKTRIM2_IRQHandler             ;< 210 CLKTRIM2_IRQn
                DCD    CLKTRIM3_IRQHandler             ;< 211 CLKTRIM3_IRQn
                DCD    MCM_IRQHandler                  ;< 212 MCM_IRQn
                DCD    VDDRDY_IRQHandler               ;< 213 VDDRDY_IRQn
                DCD    FMU_CFG_IRQHandler              ;< 214 FMU_CFG_IRQn
                DCD    FMU_EVT_IRQHandler              ;< 215 FMU_EVT_IRQn
                DCD    CLB1_IRQHandler                 ;< 216 CLB1_CFG_IRQn
                DCD    CLB2_IRQHandler                 ;< 217 CLB2_CFG_IRQn
                DCD    CLB3_IRQHandler                 ;< 218 CLB3_CFG_IRQn
                DCD    CLB4_IRQHandler                 ;< 219 CLB4_CFG_IRQn
                DCD    CLB5_IRQHandler                 ;< 220 CLB5_CFG_IRQn
                DCD    CLB6_IRQHandler                 ;< 221 CLB6_CFG_IRQn
                DCD    EMIF_IRQHandler                 ;< 222 CLB6_CFG_IRQn
                DCD    UPP_IRQHandler                  ;< 223 CLB6_CFG_IRQn
                DCD    MU_IRQHandler                   ;< 224 MU_IRQn
                DCD    MMATH_IRQHandler                ;< 225 MMATH_IRQn
                DCD    EXTI_TXEV_IRQHandler            ;< 226 EXTI_TXEV_IRQn


                THUMB
                PUBWEAK Reset_Handler
                SECTION .text:CODE:NOROOT:REORDER(2)
Reset_Handler
                CPSID   I               ; Mask interrupts
        
                ; vector table relocation
                LDR     R0, =0xE000ED08
                LDR     R1, =__vector_table
                STR     R1, [R0]

                ; Initialize the stack pointer
                LDR     R0, =sfe(CSTACK)
                MOV     R13, R0

                CPSIE   I               ; Unmask interrupts

                LDR     R0, =SystemInit
                BLX     R0
                LDR     R0, =__iar_program_start
                BX      R0

                PUBWEAK NMI_Handler
                SECTION .text:CODE:NOROOT:REORDER(1)
NMI_Handler
                B NMI_Handler

                PUBWEAK HardFault_Handler
                SECTION .text:CODE:NOROOT:REORDER(1)
HardFault_Handler
                B HardFault_Handler

                PUBWEAK MemManage_Handler
                SECTION .text:CODE:NOROOT:REORDER(1)
MemManage_Handler
                B MemManage_Handler

                PUBWEAK BusFault_Handler
                SECTION .text:CODE:NOROOT:REORDER(1)
BusFault_Handler
                B BusFault_Handler

                PUBWEAK UsageFault_Handler
                SECTION .text:CODE:NOROOT:REORDER(1)
UsageFault_Handler
                B UsageFault_Handler

                PUBWEAK SVC_Handler
                SECTION .text:CODE:NOROOT:REORDER(1)
SVC_Handler
                B SVC_Handler

                PUBWEAK DebugMon_Handler
                SECTION .text:CODE:NOROOT:REORDER(1)
DebugMon_Handler
                B DebugMon_Handler

                PUBWEAK PendSV_Handler
                SECTION .text:CODE:NOROOT:REORDER(1)
PendSV_Handler
                B PendSV_Handler

                PUBWEAK SysTick_Handler
                SECTION .text:CODE:NOROOT:REORDER(1)
SysTick_Handler
                B SysTick_Handler

                PUBWEAK WWDG_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
WWDG_IRQHandler
                B WWDG_IRQHandler

                PUBWEAK IWDG1_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
IWDG1_IRQHandler
                B IWDG1_IRQHandler

                PUBWEAK IWDG2_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
IWDG2_IRQHandler
                B IWDG2_IRQHandler

                PUBWEAK LVD_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
LVD_IRQHandler
                B LVD_IRQHandler

                PUBWEAK FLASH_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
FLASH_IRQHandler
                B FLASH_IRQHandler

                PUBWEAK FLASH_ECCERR_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
FLASH_ECCERR_IRQHandler
                B FLASH_ECCERR_IRQHandler

                PUBWEAK RAM_ECCERR_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
RAM_ECCERR_IRQHandler
                B RAM_ECCERR_IRQHandler

                PUBWEAK RCC_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
RCC_IRQHandler
                B RCC_IRQHandler

                PUBWEAK EXTI3_0_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EXTI3_0_IRQHandler
                B EXTI3_0_IRQHandler

                PUBWEAK EXTI7_4_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EXTI7_4_IRQHandler
                B EXTI7_4_IRQHandler

                PUBWEAK EXTI11_8_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EXTI11_8_IRQHandler
                B EXTI11_8_IRQHandler

                PUBWEAK EXTI15_12_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EXTI15_12_IRQHandler
                B EXTI15_12_IRQHandler

                PUBWEAK EXTI_CMP_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EXTI_CMP_IRQHandler
                B EXTI_CMP_IRQHandler

                PUBWEAK EXTI_XINT2_1_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EXTI_XINT2_1_IRQHandler
                B EXTI_XINT2_1_IRQHandler

                PUBWEAK EXTI_XINT5_3_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EXTI_XINT5_3_IRQHandler
                B EXTI_XINT5_3_IRQHandler

                PUBWEAK EDMA1_CH0_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH0_IRQHandler
                B EDMA1_CH0_IRQHandler

                PUBWEAK EDMA1_CH1_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH1_IRQHandler
                B EDMA1_CH1_IRQHandler

                PUBWEAK EDMA1_CH2_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH2_IRQHandler
                B EDMA1_CH2_IRQHandler

                PUBWEAK EDMA1_CH3_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH3_IRQHandler
                B EDMA1_CH3_IRQHandler

                PUBWEAK EDMA1_CH4_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH4_IRQHandler
                B EDMA1_CH4_IRQHandler

                PUBWEAK EDMA1_CH5_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH5_IRQHandler
                B EDMA1_CH5_IRQHandler

                PUBWEAK EDMA1_CH6_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH6_IRQHandler
                B EDMA1_CH6_IRQHandler

                PUBWEAK EDMA1_CH7_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH7_IRQHandler
                B EDMA1_CH7_IRQHandler

                PUBWEAK EDMA1_CH8_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH8_IRQHandler
                B EDMA1_CH8_IRQHandler

                PUBWEAK EDMA1_CH9_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH9_IRQHandler
                B EDMA1_CH9_IRQHandler

                PUBWEAK EDMA1_CH10_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH10_IRQHandler
                B EDMA1_CH10_IRQHandler

                PUBWEAK EDMA1_CH11_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH11_IRQHandler
                B EDMA1_CH11_IRQHandler

                PUBWEAK EDMA1_CH12_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH12_IRQHandler
                B EDMA1_CH12_IRQHandler

                PUBWEAK EDMA1_CH13_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH13_IRQHandler
                B EDMA1_CH13_IRQHandler

                PUBWEAK EDMA1_CH14_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH14_IRQHandler
                B EDMA1_CH14_IRQHandler

                PUBWEAK EDMA1_CH15_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH15_IRQHandler
                B EDMA1_CH15_IRQHandler

                PUBWEAK EDMA1_CH16_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH16_IRQHandler
                B EDMA1_CH16_IRQHandler

                PUBWEAK EDMA1_CH17_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH17_IRQHandler
                B EDMA1_CH17_IRQHandler

                PUBWEAK EDMA1_CH18_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH18_IRQHandler
                B EDMA1_CH18_IRQHandler

                PUBWEAK EDMA1_CH19_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH19_IRQHandler
                B EDMA1_CH19_IRQHandler

                PUBWEAK EDMA1_CH20_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH20_IRQHandler
                B EDMA1_CH20_IRQHandler

                PUBWEAK EDMA1_CH21_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH21_IRQHandler
                B EDMA1_CH21_IRQHandler

                PUBWEAK EDMA1_CH22_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH22_IRQHandler
                B EDMA1_CH22_IRQHandler

                PUBWEAK EDMA1_CH23_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH23_IRQHandler
                B EDMA1_CH23_IRQHandler

                PUBWEAK EDMA1_CH24_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH24_IRQHandler
                B EDMA1_CH24_IRQHandler

                PUBWEAK EDMA1_CH25_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH25_IRQHandler
                B EDMA1_CH25_IRQHandler

                PUBWEAK EDMA1_CH26_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH26_IRQHandler
                B EDMA1_CH26_IRQHandler

                PUBWEAK EDMA1_CH27_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH27_IRQHandler
                B EDMA1_CH27_IRQHandler

                PUBWEAK EDMA1_CH28_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH28_IRQHandler
                B EDMA1_CH28_IRQHandler

                PUBWEAK EDMA1_CH29_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH29_IRQHandler
                B EDMA1_CH29_IRQHandler

                PUBWEAK EDMA1_CH30_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH30_IRQHandler
                B EDMA1_CH30_IRQHandler

                PUBWEAK EDMA1_CH31_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_CH31_IRQHandler
                B EDMA1_CH31_IRQHandler

                PUBWEAK EDMA1_ERR_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA1_ERR_IRQHandler
                B EDMA1_ERR_IRQHandler

                PUBWEAK EDMA2_CH0_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH0_IRQHandler
                B EDMA2_CH0_IRQHandler

                PUBWEAK EDMA2_CH1_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH1_IRQHandler
                B EDMA2_CH1_IRQHandler

                PUBWEAK EDMA2_CH2_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH2_IRQHandler
                B EDMA2_CH2_IRQHandler

                PUBWEAK EDMA2_CH3_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH3_IRQHandler
                B EDMA2_CH3_IRQHandler

                PUBWEAK EDMA2_CH4_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH4_IRQHandler
                B EDMA2_CH4_IRQHandler

                PUBWEAK EDMA2_CH5_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH5_IRQHandler
                B EDMA2_CH5_IRQHandler

                PUBWEAK EDMA2_CH6_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH6_IRQHandler
                B EDMA2_CH6_IRQHandler

                PUBWEAK EDMA2_CH7_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH7_IRQHandler
                B EDMA2_CH7_IRQHandler

                PUBWEAK EDMA2_CH8_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH8_IRQHandler
                B EDMA2_CH8_IRQHandler

                PUBWEAK EDMA2_CH9_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH9_IRQHandler
                B EDMA2_CH9_IRQHandler

                PUBWEAK EDMA2_CH10_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH10_IRQHandler
                B EDMA2_CH10_IRQHandler

                PUBWEAK EDMA2_CH11_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH11_IRQHandler
                B EDMA2_CH11_IRQHandler

                PUBWEAK EDMA2_CH12_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH12_IRQHandler
                B EDMA2_CH12_IRQHandler

                PUBWEAK EDMA2_CH13_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH13_IRQHandler
                B EDMA2_CH13_IRQHandler

                PUBWEAK EDMA2_CH14_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH14_IRQHandler
                B EDMA2_CH14_IRQHandler

                PUBWEAK EDMA2_CH15_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH15_IRQHandler
                B EDMA2_CH15_IRQHandler

                PUBWEAK EDMA2_CH16_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH16_IRQHandler
                B EDMA2_CH16_IRQHandler

                PUBWEAK EDMA2_CH17_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH17_IRQHandler
                B EDMA2_CH17_IRQHandler

                PUBWEAK EDMA2_CH18_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH18_IRQHandler
                B EDMA2_CH18_IRQHandler

                PUBWEAK EDMA2_CH19_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH19_IRQHandler
                B EDMA2_CH19_IRQHandler

                PUBWEAK EDMA2_CH20_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH20_IRQHandler
                B EDMA2_CH20_IRQHandler

                PUBWEAK EDMA2_CH21_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH21_IRQHandler
                B EDMA2_CH21_IRQHandler

                PUBWEAK EDMA2_CH22_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH22_IRQHandler
                B EDMA2_CH22_IRQHandler

                PUBWEAK EDMA2_CH23_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH23_IRQHandler
                B EDMA2_CH23_IRQHandler

                PUBWEAK EDMA2_CH24_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH24_IRQHandler
                B EDMA2_CH24_IRQHandler

                PUBWEAK EDMA2_CH25_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH25_IRQHandler
                B EDMA2_CH25_IRQHandler

                PUBWEAK EDMA2_CH26_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH26_IRQHandler
                B EDMA2_CH26_IRQHandler

                PUBWEAK EDMA2_CH27_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH27_IRQHandler
                B EDMA2_CH27_IRQHandler

                PUBWEAK EDMA2_CH28_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH28_IRQHandler
                B EDMA2_CH28_IRQHandler

                PUBWEAK EDMA2_CH29_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH29_IRQHandler
                B EDMA2_CH29_IRQHandler

                PUBWEAK EDMA2_CH30_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH30_IRQHandler
                B EDMA2_CH30_IRQHandler

                PUBWEAK EDMA2_CH31_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_CH31_IRQHandler
                B EDMA2_CH31_IRQHandler

                PUBWEAK EDMA2_ERR_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EDMA2_ERR_IRQHandler
                B EDMA2_ERR_IRQHandler

                PUBWEAK ADCA_CONV_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
ADCA_CONV_IRQHandler
                B ADCA_CONV_IRQHandler

                PUBWEAK ADCA_EVENT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
ADCA_EVENT_IRQHandler
                B ADCA_EVENT_IRQHandler

                PUBWEAK ADCB_CONV_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
ADCB_CONV_IRQHandler
                B ADCB_CONV_IRQHandler

                PUBWEAK ADCB_EVENT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
ADCB_EVENT_IRQHandler
                B ADCB_EVENT_IRQHandler

                PUBWEAK ADCC_CONV_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
ADCC_CONV_IRQHandler
                B ADCC_CONV_IRQHandler

                PUBWEAK ADCC_EVENT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
ADCC_EVENT_IRQHandler
                B ADCC_EVENT_IRQHandler

                PUBWEAK ADCD_CONV_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
ADCD_CONV_IRQHandler
                B ADCD_CONV_IRQHandler

                PUBWEAK ADCD_EVENT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
ADCD_EVENT_IRQHandler
                B ADCD_EVENT_IRQHandler

                PUBWEAK ADC_SAFE_CHK_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
ADC_SAFE_CHK_IRQHandler
                B ADC_SAFE_CHK_IRQHandler

                PUBWEAK EPWM1_TZINT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM1_TZINT_IRQHandler
                B EPWM1_TZINT_IRQHandler

                PUBWEAK EPWM2_TZINT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM2_TZINT_IRQHandler
                B EPWM2_TZINT_IRQHandler

                PUBWEAK EPWM3_TZINT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM3_TZINT_IRQHandler
                B EPWM3_TZINT_IRQHandler

                PUBWEAK EPWM4_TZINT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM4_TZINT_IRQHandler
                B EPWM4_TZINT_IRQHandler

                PUBWEAK EPWM5_TZINT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM5_TZINT_IRQHandler
                B EPWM5_TZINT_IRQHandler

                PUBWEAK EPWM6_TZINT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM6_TZINT_IRQHandler
                B EPWM6_TZINT_IRQHandler

                PUBWEAK EPWM7_TZINT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM7_TZINT_IRQHandler
                B EPWM7_TZINT_IRQHandler

                PUBWEAK EPWM8_TZINT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM8_TZINT_IRQHandler
                B EPWM8_TZINT_IRQHandler

                PUBWEAK EPWM9_TZINT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM9_TZINT_IRQHandler
                B EPWM9_TZINT_IRQHandler

                PUBWEAK EPWM10_TZINT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM10_TZINT_IRQHandler
                B EPWM10_TZINT_IRQHandler

                PUBWEAK EPWM11_TZINT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM11_TZINT_IRQHandler
                B EPWM11_TZINT_IRQHandler

                PUBWEAK EPWM12_TZINT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM12_TZINT_IRQHandler
                B EPWM12_TZINT_IRQHandler

                PUBWEAK EPWM13_TZINT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM13_TZINT_IRQHandler
                B EPWM13_TZINT_IRQHandler

                PUBWEAK EPWM14_TZINT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM14_TZINT_IRQHandler
                B EPWM14_TZINT_IRQHandler

                PUBWEAK EPWM15_TZINT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM15_TZINT_IRQHandler
                B EPWM15_TZINT_IRQHandler

                PUBWEAK EPWM16_TZINT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM16_TZINT_IRQHandler
                B EPWM16_TZINT_IRQHandler

                PUBWEAK EPWM17_TZINT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM17_TZINT_IRQHandler
                B EPWM17_TZINT_IRQHandler

                PUBWEAK EPWM18_TZINT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM18_TZINT_IRQHandler
                B EPWM18_TZINT_IRQHandler

                PUBWEAK EPWM1_INT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM1_INT_IRQHandler
                B EPWM1_INT_IRQHandler

                PUBWEAK EPWM2_INT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM2_INT_IRQHandler
                B EPWM2_INT_IRQHandler

                PUBWEAK EPWM3_INT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM3_INT_IRQHandler
                B EPWM3_INT_IRQHandler

                PUBWEAK EPWM4_INT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM4_INT_IRQHandler
                B EPWM4_INT_IRQHandler

                PUBWEAK EPWM5_INT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM5_INT_IRQHandler
                B EPWM5_INT_IRQHandler

                PUBWEAK EPWM6_INT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM6_INT_IRQHandler
                B EPWM6_INT_IRQHandler

                PUBWEAK EPWM7_INT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM7_INT_IRQHandler
                B EPWM7_INT_IRQHandler

                PUBWEAK EPWM8_INT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM8_INT_IRQHandler
                B EPWM8_INT_IRQHandler

                PUBWEAK EPWM9_INT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM9_INT_IRQHandler
                B EPWM9_INT_IRQHandler

                PUBWEAK EPWM10_INT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM10_INT_IRQHandler
                B EPWM10_INT_IRQHandler

                PUBWEAK EPWM11_INT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM11_INT_IRQHandler
                B EPWM11_INT_IRQHandler

                PUBWEAK EPWM12_INT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM12_INT_IRQHandler
                B EPWM12_INT_IRQHandler

                PUBWEAK EPWM13_INT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM13_INT_IRQHandler
                B EPWM13_INT_IRQHandler

                PUBWEAK EPWM14_INT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM14_INT_IRQHandler
                B EPWM14_INT_IRQHandler

                PUBWEAK EPWM15_INT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM15_INT_IRQHandler
                B EPWM15_INT_IRQHandler

                PUBWEAK EPWM16_INT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM16_INT_IRQHandler
                B EPWM16_INT_IRQHandler

                PUBWEAK EPWM17_INT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM17_INT_IRQHandler
                B EPWM17_INT_IRQHandler

                PUBWEAK EPWM18_INT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPWM18_INT_IRQHandler
                B EPWM18_INT_IRQHandler

                PUBWEAK ECAP1_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
ECAP1_IRQHandler
                B ECAP1_IRQHandler

                PUBWEAK ECAP2_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
ECAP2_IRQHandler
                B ECAP2_IRQHandler

                PUBWEAK ECAP3_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
ECAP3_IRQHandler
                B ECAP3_IRQHandler

                PUBWEAK ECAP4_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
ECAP4_IRQHandler
                B ECAP4_IRQHandler

                PUBWEAK ECAP5_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
ECAP5_IRQHandler
                B ECAP5_IRQHandler

                PUBWEAK ECAP6_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
ECAP6_IRQHandler
                B ECAP6_IRQHandler

                PUBWEAK ECAP7_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
ECAP7_IRQHandler
                B ECAP7_IRQHandler

                PUBWEAK EQEP1_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EQEP1_IRQHandler
                B EQEP1_IRQHandler

                PUBWEAK EQEP2_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EQEP2_IRQHandler
                B EQEP2_IRQHandler

                PUBWEAK EQEP3_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EQEP3_IRQHandler
                B EQEP3_IRQHandler

                PUBWEAK EQEP4_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EQEP4_IRQHandler
                B EQEP4_IRQHandler

                PUBWEAK EQEP5_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EQEP5_IRQHandler
                B EQEP5_IRQHandler

                PUBWEAK EQEP6_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EQEP6_IRQHandler
                B EQEP6_IRQHandler

                PUBWEAK EPG_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EPG_IRQHandler
                B EPG_IRQHandler

                PUBWEAK SDFM1_DR_1_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
SDFM1_DR_1_IRQHandler
                B SDFM1_DR_1_IRQHandler

                PUBWEAK SDFM1_DR_2_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
SDFM1_DR_2_IRQHandler
                B SDFM1_DR_2_IRQHandler

                PUBWEAK SDFM1_DR_3_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
SDFM1_DR_3_IRQHandler
                B SDFM1_DR_3_IRQHandler

                PUBWEAK SDFM1_DR_4_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
SDFM1_DR_4_IRQHandler
                B SDFM1_DR_4_IRQHandler

                PUBWEAK SDFM1_ERR_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
SDFM1_ERR_IRQHandler
                B SDFM1_ERR_IRQHandler

                PUBWEAK SDFM2_DR_1_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
SDFM2_DR_1_IRQHandler
                B SDFM2_DR_1_IRQHandler

                PUBWEAK SDFM2_DR_2_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
SDFM2_DR_2_IRQHandler
                B SDFM2_DR_2_IRQHandler

                PUBWEAK SDFM2_DR_3_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
SDFM2_DR_3_IRQHandler
                B SDFM2_DR_3_IRQHandler

                PUBWEAK SDFM2_DR_4_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
SDFM2_DR_4_IRQHandler
                B SDFM2_DR_4_IRQHandler

                PUBWEAK SDFM2_ERR_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
SDFM2_ERR_IRQHandler
                B SDFM2_ERR_IRQHandler

                PUBWEAK SDFM3_DR_1_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
SDFM3_DR_1_IRQHandler
                B SDFM3_DR_1_IRQHandler

                PUBWEAK SDFM3_DR_2_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
SDFM3_DR_2_IRQHandler
                B SDFM3_DR_2_IRQHandler

                PUBWEAK SDFM3_DR_3_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
SDFM3_DR_3_IRQHandler
                B SDFM3_DR_3_IRQHandler

                PUBWEAK SDFM3_DR_4_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
SDFM3_DR_4_IRQHandler
                B SDFM3_DR_4_IRQHandler

                PUBWEAK SDFM3_ERR_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
SDFM3_ERR_IRQHandler
                B SDFM3_ERR_IRQHandler

                PUBWEAK SDFM4_DR_1_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
SDFM4_DR_1_IRQHandler
                B SDFM4_DR_1_IRQHandler

                PUBWEAK SDFM4_DR_2_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
SDFM4_DR_2_IRQHandler
                B SDFM4_DR_2_IRQHandler

                PUBWEAK SDFM4_DR_3_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
SDFM4_DR_3_IRQHandler
                B SDFM4_DR_3_IRQHandler

                PUBWEAK SDFM4_DR_4_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
SDFM4_DR_4_IRQHandler
                B SDFM4_DR_4_IRQHandler

                PUBWEAK SDFM4_ERR_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
SDFM4_ERR_IRQHandler
                B SDFM4_ERR_IRQHandler

                PUBWEAK LPTIM_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
LPTIM_IRQHandler
                B LPTIM_IRQHandler

                PUBWEAK CAN1_1_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
CAN1_1_IRQHandler
                B CAN1_1_IRQHandler

                PUBWEAK CAN1_2_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
CAN1_2_IRQHandler
                B CAN1_2_IRQHandler

                PUBWEAK CAN1_ECC_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
CAN1_ECC_IRQHandler
                B CAN1_ECC_IRQHandler

                PUBWEAK CAN1_WKUP_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
CAN1_WKUP_IRQHandler
                B CAN1_WKUP_IRQHandler

                PUBWEAK CANFD1_1_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
CANFD1_1_IRQHandler
                B CANFD1_1_IRQHandler

                PUBWEAK CANFD1_2_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
CANFD1_2_IRQHandler
                B CANFD1_2_IRQHandler

                PUBWEAK CANFD1_ECC_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
CANFD1_ECC_IRQHandler
                B CANFD1_ECC_IRQHandler

                PUBWEAK CANFD1_WKUP_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
CANFD1_WKUP_IRQHandler
                B CANFD1_WKUP_IRQHandler

                PUBWEAK CANFD2_1_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
CANFD2_1_IRQHandler
                B CANFD2_1_IRQHandler

                PUBWEAK CANFD2_2_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
CANFD2_2_IRQHandler
                B CANFD2_2_IRQHandler

                PUBWEAK CANFD2_ECC_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
CANFD2_ECC_IRQHandler
                B CANFD2_ECC_IRQHandler

                PUBWEAK CANFD2_WKUP_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
CANFD2_WKUP_IRQHandler
                B CANFD2_WKUP_IRQHandler

                PUBWEAK BTIM1_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
BTIM1_IRQHandler
                B BTIM1_IRQHandler

                PUBWEAK BTIM2_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
BTIM2_IRQHandler
                B BTIM2_IRQHandler

                PUBWEAK STIM1_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
STIM1_IRQHandler
                B STIM1_IRQHandler

                PUBWEAK STIM2_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
STIM2_IRQHandler
                B STIM2_IRQHandler

                PUBWEAK STIM3_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
STIM3_IRQHandler
                B STIM3_IRQHandler

                PUBWEAK TIM1_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
TIM1_IRQHandler
                B TIM1_IRQHandler

                PUBWEAK TIM2_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
TIM2_IRQHandler
                B TIM2_IRQHandler

                PUBWEAK AWK_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
AWK_IRQHandler
                B AWK_IRQHandler

                PUBWEAK LIN1_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
LIN1_IRQHandler
                B LIN1_IRQHandler

                PUBWEAK LIN2_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
LIN2_IRQHandler
                B LIN2_IRQHandler

                PUBWEAK I2C1_MST_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
I2C1_MST_IRQHandler
                B I2C1_MST_IRQHandler

                PUBWEAK I2C1_SLV_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
I2C1_SLV_IRQHandler
                B I2C1_SLV_IRQHandler

                PUBWEAK I2C2_MST_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
I2C2_MST_IRQHandler
                B I2C2_MST_IRQHandler

                PUBWEAK I2C2_SLV_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
I2C2_SLV_IRQHandler
                B I2C2_SLV_IRQHandler

                PUBWEAK PMBUS_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
PMBUS_IRQHandler
                B PMBUS_IRQHandler

                PUBWEAK SPI1_RX_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
SPI1_RX_IRQHandler
                B SPI1_RX_IRQHandler

                PUBWEAK SPI1_TX_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
SPI1_TX_IRQHandler
                B SPI1_TX_IRQHandler

                PUBWEAK SPI2_RX_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
SPI2_RX_IRQHandler
                B SPI2_RX_IRQHandler

                PUBWEAK SPI2_TX_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
SPI2_TX_IRQHandler
                B SPI2_TX_IRQHandler

                PUBWEAK SPI3_RX_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
SPI3_RX_IRQHandler
                B SPI3_RX_IRQHandler

                PUBWEAK SPI3_TX_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
SPI3_TX_IRQHandler
                B SPI3_TX_IRQHandler

                PUBWEAK SPI4_RX_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
SPI4_RX_IRQHandler
                B SPI4_RX_IRQHandler

                PUBWEAK SPI4_TX_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
SPI4_TX_IRQHandler
                B SPI4_TX_IRQHandler

                PUBWEAK UART1_TX_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
UART1_TX_IRQHandler
                B UART1_TX_IRQHandler

                PUBWEAK UART1_RX_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
UART1_RX_IRQHandler
                B UART1_RX_IRQHandler

                PUBWEAK UART2_TX_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
UART2_TX_IRQHandler
                B UART2_TX_IRQHandler

                PUBWEAK UART2_RX_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
UART2_RX_IRQHandler
                B UART2_RX_IRQHandler

                PUBWEAK UART3_TX_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
UART3_TX_IRQHandler
                B UART3_TX_IRQHandler

                PUBWEAK UART3_RX_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
UART3_RX_IRQHandler
                B UART3_RX_IRQHandler

                PUBWEAK UART4_TX_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
UART4_TX_IRQHandler
                B UART4_TX_IRQHandler

                PUBWEAK UART4_RX_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
UART4_RX_IRQHandler
                B UART4_RX_IRQHandler

                PUBWEAK HASH_AES_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
HASH_AES_IRQHandler
                B HASH_AES_IRQHandler

                PUBWEAK TRNG_INT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
TRNG_INT_IRQHandler
                B TRNG_INT_IRQHandler

                PUBWEAK QSPI_INTR_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
QSPI_INTR_IRQHandler
                B QSPI_INTR_IRQHandler

                PUBWEAK EMATH_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EMATH_IRQHandler
                B EMATH_IRQHandler

                PUBWEAK CLKTRIM1_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
CLKTRIM1_IRQHandler
                B CLKTRIM1_IRQHandler

                PUBWEAK CLKTRIM2_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
CLKTRIM2_IRQHandler
                B CLKTRIM2_IRQHandler

                PUBWEAK CLKTRIM3_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
CLKTRIM3_IRQHandler
                B CLKTRIM3_IRQHandler

                PUBWEAK MCM_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
MCM_IRQHandler
                B MCM_IRQHandler

                PUBWEAK VDDRDY_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
VDDRDY_IRQHandler
                B VDDRDY_IRQHandler

                PUBWEAK FMU_CFG_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
FMU_CFG_IRQHandler
                B FMU_CFG_IRQHandler

                PUBWEAK FMU_EVT_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
FMU_EVT_IRQHandler
                B FMU_EVT_IRQHandler

                PUBWEAK CLB1_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
CLB1_IRQHandler
                B CLB1_IRQHandler

                PUBWEAK CLB2_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
CLB2_IRQHandler
                B CLB2_IRQHandler

                PUBWEAK CLB3_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
CLB3_IRQHandler
                B CLB3_IRQHandler

                PUBWEAK CLB4_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
CLB4_IRQHandler
                B CLB4_IRQHandler

                PUBWEAK CLB5_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
CLB5_IRQHandler
                B CLB5_IRQHandler

                PUBWEAK CLB6_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
CLB6_IRQHandler
                B CLB6_IRQHandler

                PUBWEAK EMIF_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EMIF_IRQHandler
                B EMIF_IRQHandler

                PUBWEAK UPP_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
UPP_IRQHandler
                B UPP_IRQHandler

                PUBWEAK MU_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
MU_IRQHandler
                B MU_IRQHandler

                PUBWEAK MMATH_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
MMATH_IRQHandler
                B MMATH_IRQHandler

                PUBWEAK EXTI_TXEV_IRQHandler
                SECTION .text:CODE:NOROOT:REORDER(1)
EXTI_TXEV_IRQHandler
                B EXTI_TXEV_IRQHandler


                END


;************************ (C) COPYRIGHT NOVOSENSE *****END OF FILE*****
