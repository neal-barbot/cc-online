/**
  * @file       NS800RT7xxx_TI_adc.h
  * @author     wangyi
  * @version    v1.0.0
  * @date       2025/05/15
  * @brief      Header file for NS800RT7xxx adc module(TI).
  *
  * @htmlonly
  * <span style="font-weight: bold">History</span>
  * @endhtmlonly
  * Version|Auther|Date|Describe
  * ------|----|------|--------
  * v1.0.0|wangyi|2025/05/15|create this file.
  * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
  * All rights reserved.</center></h2>
  */
#ifndef __NS800RT7XXX_TI_ADC_H__
#define __NS800RT7XXX_TI_ADC_H__


#ifdef __cplusplus
extern "C" {
#endif

#if defined (NS800RT7P65X)
  #include "NS800RT7P65x.h"
#endif 



/*******************************************************************************
 * Definitions
 ******************************************************************************/
/* ADC Individual Register Bit Definitions: */
struct ADCCTL1_BITS {                   /*  bits description */
    volatile uint32_t DL_CAP_SEL:1;                 /* 0 Unit of period value for the delay capture function */
    volatile uint32_t SYNCOUT_SEL:1;                /* 1 */
    volatile uint32_t INTPULSEPOS:1;                /* 2 ADC Interrupt Pulse Position */
    volatile uint32_t rsvd1:4;                      /* 6:3 Reserved */
    volatile uint32_t ADC_EN:1;                     /* 7 ADC Power Down */
    volatile uint32_t ADC_BSYCHN:4;                 /* 12:8 ADC Busy Channel */
    volatile uint32_t ADC_BSY:1;                    /* 13 ADC Busy */
    volatile uint32_t rsvd2:1;                      /* 14 Reserved */
    volatile uint32_t TDMAEN:1;                     /* 15 DMAEN */
    volatile uint32_t CONV_MODE:1;                  /* 16 Conversion window size definition */
    volatile uint32_t rsvd3:15;                     /* 31:17 Reserved */
};

union ADCCTL1_REG {
    volatile uint32_t  all;
    struct  ADCCTL1_BITS  bit;
};

struct ADCCTL2_BITS {                    /* bits description */
    volatile uint32_t PRESCALE:6;                   /* 5:0 ADC Clock Prescaler */
    volatile uint32_t SYNCEN:1;                     /* 6 SYNCEN */
    volatile uint32_t rsvd1:25;                     /* 31:7 Reserved */
};

union ADCCTL2_REG {
    volatile uint32_t  all;
    struct  ADCCTL2_BITS  bit;
};

struct ADCBURSTCTL_BITS {                /* bits description */
    volatile uint32_t BURST_TRIGSEL:7;              /* 6:0 SOC Burst Trigger Source Select */
    volatile uint32_t BURST_SOFT_TRIG:1;            /* 7 Soft Trigger */
    volatile uint32_t BURST_SIZE:4;                 /* 12:8 SOC Burst Size Select */
    volatile uint32_t rsvd1:2;                      /* 14:13 Reserved */
    volatile uint32_t BURST_EN:1;                   /* 15 SOC Burst Mode Enable */
    volatile uint32_t rsvd2:16;                     /* 31:16 Reserved */
};

union ADCBURSTCTL_REG {
    volatile uint32_t  all;
    struct  ADCBURSTCTL_BITS  bit;
};

struct ADCINTFLG_BITS {                  /* bits description */
    volatile uint32_t ADC_INT1_FLAG:1;                    /* 0 ADC Interrupt 1 Flag */
    volatile uint32_t ADC_INT2_FLAG:1;                    /* 1 ADC Interrupt 2 Flag */
    volatile uint32_t ADC_INT3_FLAG:1;                    /* 2 ADC Interrupt 3 Flag */
    volatile uint32_t ADC_INT4_FLAG:1;                    /* 3 ADC Interrupt 4 Flag */
    volatile uint32_t ADCINT1RESULT:1;                    /* 4 Flag */
    volatile uint32_t ADCINT2RESULT:1;                    /* 5 Flag */
    volatile uint32_t ADCINT3RESULT:1;                    /* 6 Flag */
    volatile uint32_t ADCINT4RESULT:1;                    /* 7 Flag */
    volatile uint32_t INT1_DMA_REQ:1;                     /* 8 Flag */
    volatile uint32_t INT2_DMA_REQ:1;                     /* 9 Flag */
    volatile uint32_t INT3_DMA_REQ:1;                     /* 10 Flag */
    volatile uint32_t INT4_DMA_REQ:1;                     /* 11 Flag */
    volatile uint32_t EVT_DMA_REQ:1;                      /* 12 Flag */
    volatile uint32_t rsvd1:19;                           /* 31:13 Reserved */
};

union ADCINTFLG_REG {
    volatile uint32_t  all;
    struct  ADCINTFLG_BITS  bit;
};

struct ADCINTFLGCLR_BITS {               /* bits description */
    volatile uint32_t ADC_INT1_FLAG_CLR:1;                    /* 0 ADC Interrupt 1 Flag Clear */
    volatile uint32_t ADC_INT2_FLAG_CLR:1;                    /* 1 ADC Interrupt 2 Flag Clear */
    volatile uint32_t ADC_INT3_FLAG_CLR:1;                    /* 2 ADC Interrupt 3 Flag Clear */
    volatile uint32_t ADC_INT4_FLAG_CLR:1;                    /* 3 ADC Interrupt 4 Flag Clear */
    volatile uint32_t rsvd1:4;                                /* 7:4 Reserved */
    volatile uint32_t ADC_INT1_DMA_REQ_CLR:1;                 /* 8 ADC Interrupt 1 Flag Clear */
    volatile uint32_t ADC_INT2_DMA_REQ_CLR:1;                 /* 9 ADC Interrupt 2 Flag Clear */
    volatile uint32_t ADC_INT3_DMA_REQ_CLR:1;                 /* 10 ADC Interrupt 3 Flag Clear */
    volatile uint32_t ADC_INT4_DMA_REQ_CLR:1;                 /* 11 ADC Interrupt 4 Flag Clear */        
    volatile uint32_t ADC_EVT_DMA_REQ_CLR:1;                  /* 12 ADC Interrupt 4 Flag Clear */
    volatile uint32_t rsvd2:19;                               /* 31:13 Reserved */
};

union ADCINTFLGCLR_REG {
    volatile uint32_t  all;
    struct  ADCINTFLGCLR_BITS  bit;
};

struct ADCINTOVF_BITS {                  /* bits description */
    volatile uint32_t ADC_INT1_OVF:1;                    /* 0 ADC Interrupt 1 Overflow Flags */
    volatile uint32_t ADC_INT2_OVF:1;                    /* 1 ADC Interrupt 2 Overflow Flags */
    volatile uint32_t ADC_INT3_OVF:1;                    /* 2 ADC Interrupt 3 Overflow Flags */
    volatile uint32_t ADC_INT4_OVF:1;                    /* 3 ADC Interrupt 4 Overflow Flags */
    volatile uint32_t rsvd1:28;                          /* 31:4 Reserved */
};

union ADCINTOVF_REG {
    volatile uint32_t  all;
    struct  ADCINTOVF_BITS  bit;
};

struct ADCINTOVFCLR_BITS {               /* bits description */
    volatile uint32_t ADC_INT1_OVF_CLR:1;                    /* 0 ADC Interrupt 1 Overflow Clear Bits */
    volatile uint32_t ADC_INT2_OVF_CLR:1;                    /* 1 ADC Interrupt 2 Overflow Clear Bits */
    volatile uint32_t ADC_INT3_OVF_CLR:1;                    /* 2 ADC Interrupt 3 Overflow Clear Bits */
    volatile uint32_t ADC_INT4_OVF_CLR:1;                    /* 3 ADC Interrupt 4 Overflow Clear Bits */
    volatile uint32_t rsvd1:28;                              /* 31:4 Reserved */
};

union ADCINTOVFCLR_REG {
    volatile uint32_t  all;
    struct  ADCINTOVFCLR_BITS  bit;
};

struct ADCINTSEL1N2_BITS {               /* bits description */
    volatile uint32_t INT1SEL:6;                      /* 5:0 ADCINT1 EOC Source Select */
    volatile uint32_t INT1_EN:1;                      /* 6 ADCINT1 Interrupt Enable */
    volatile uint32_t INT1_CONT:1;                    /* 7 ADCINT1 Continue to Interrupt Mode */
    volatile uint32_t INT2SEL:6;                      /* 13:8 ADCINT2 EOC Source Select */
    volatile uint32_t INT2_EN:1;                      /* 14 ADCINT2 Interrupt Enable */
    volatile uint32_t INT2_CONT:1;                    /* 15 ADCINT2 Continue to Interrupt Mode */
    volatile uint32_t rsvd1:16;                       /* 31:16 Reserved */
};

union ADCINTSEL1N2_REG {
    volatile uint32_t  all;
    struct  ADCINTSEL1N2_BITS  bit;
};

struct ADCINTSEL3N4_BITS {               /* bits description */
    volatile uint32_t INT3SEL:6;                      /* 5:0 ADCINT3 EOC Source Select */
    volatile uint32_t INT3_EN:1;                      /* 6 ADCINT3 Interrupt Enable */
    volatile uint32_t INT3_CONT:1;                    /* 7 ADCINT3 Continue to Interrupt Mode */
    volatile uint32_t INT4SEL:6;                      /* 13:8 ADCINT4 EOC Source Select */
    volatile uint32_t INT4_EN:1;                      /* 14 ADCINT4 Interrupt Enable */
    volatile uint32_t INT4_CONT:1;                    /* 15 ADCINT4 Continue to Interrupt Mode */
    volatile uint32_t rsvd1:16;                       /* 31:16 Reserved */
};

union ADCINTSEL3N4_REG {
    volatile uint32_t  all;
    struct  ADCINTSEL3N4_BITS  bit;
};

struct ADCSOCPRICTL_BITS {               /* bits description */
    volatile uint32_t SOCPRIORITY:6;                /* 5:0 SOC Priority */
    volatile uint32_t RRPOINTER:6;                  /* 11:6 Round Robin Pointer */
    volatile uint32_t rsvd1:20;                     /* 31:12 Reserved */
};

union ADCSOCPRICTL_REG {
    volatile uint32_t  all;
    struct  ADCSOCPRICTL_BITS  bit;
};

struct ADCINTSOCSEL1_BITS {              /* bits description */
    volatile uint32_t SOC0_INT_TRIG:2;                       /* 1:0 SOC0 ADC Interrupt Trigger Select */
    volatile uint32_t SOC1_INT_TRIG:2;                       /* 3:2 SOC1 ADC Interrupt Trigger Select */
    volatile uint32_t SOC2_INT_TRIG:2;                       /* 5:4 SOC2 ADC Interrupt Trigger Select */
    volatile uint32_t SOC3_INT_TRIG:2;                       /* 7:6 SOC3 ADC Interrupt Trigger Select */
    volatile uint32_t SOC4_INT_TRIG:2;                       /* 9:8 SOC4 ADC Interrupt Trigger Select */
    volatile uint32_t SOC5_INT_TRIG:2;                       /* 11:10 SOC5 ADC Interrupt Trigger Select */
    volatile uint32_t SOC6_INT_TRIG:2;                       /* 13:12 SOC6 ADC Interrupt Trigger Select */
    volatile uint32_t SOC7_INT_TRIG:2;                       /* 15:14 SOC7 ADC Interrupt Trigger Select */
    volatile uint32_t SOC8_INT_TRIG:2;                       /* 17:16 SOC8 ADC Interrupt Trigger Select */
    volatile uint32_t SOC9_INT_TRIG:2;                       /* 19:18 SOC9 ADC Interrupt Trigger Select */
    volatile uint32_t SOC10_INT_TRIG:2;                      /* 21:20 SOC10 ADC Interrupt Trigger Select */
    volatile uint32_t SOC11_INT_TRIG:2;                      /* 23:22 SOC11 ADC Interrupt Trigger Select */
    volatile uint32_t SOC12_INT_TRIG:2;                      /* 25:24 SOC12 ADC Interrupt Trigger Select */
    volatile uint32_t SOC13_INT_TRIG:2;                      /* 27:26 SOC13 ADC Interrupt Trigger Select */
    volatile uint32_t SOC14_INT_TRIG:2;                      /* 29:28 SOC14 ADC Interrupt Trigger Select */
    volatile uint32_t SOC15_INT_TRIG:2;                      /* 31:30 SOC15 ADC Interrupt Trigger Select */
};

union ADCINTSOCSEL1_REG {
    volatile uint32_t  all;
    struct  ADCINTSOCSEL1_BITS  bit;
};

struct ADCINTSOCSEL2_BITS {              /* bits description */
    volatile uint32_t SOC16_INT_TRIG:2;                      /* 1:0 SOC16 ADC Interrupt Trigger Select */
    volatile uint32_t SOC17_INT_TRIG:2;                      /* 3:2 SOC17 ADC Interrupt Trigger Select */
    volatile uint32_t SOC18_INT_TRIG:2;                      /* 5:4 SOC18 ADC Interrupt Trigger Select */
    volatile uint32_t SOC19_INT_TRIG:2;                      /* 7:6 SOC19 ADC Interrupt Trigger Select */
    volatile uint32_t SOC20_INT_TRIG:2;                      /* 9:8 SOC20 ADC Interrupt Trigger Select */
    volatile uint32_t SOC21_INT_TRIG:2;                      /* 11:10 SOC21 ADC Interrupt Trigger Select */
    volatile uint32_t SOC22_INT_TRIG:2;                      /* 13:12 SOC22 ADC Interrupt Trigger Select */
    volatile uint32_t SOC23_INT_TRIG:2;                      /* 15:14 SOC23 ADC Interrupt Trigger Select */
    volatile uint32_t SOC24_INT_TRIG:2;                      /* 17:16 SOC24 ADC Interrupt Trigger Select */
    volatile uint32_t SOC25_INT_TRIG:2;                      /* 19:18 SOC25 ADC Interrupt Trigger Select */
    volatile uint32_t SOC26_INT_TRIG:2;                      /* 11:10 SOC26 ADC Interrupt Trigger Select */
    volatile uint32_t SOC27_INT_TRIG:2;                      /* 13:12 SOC27 ADC Interrupt Trigger Select */
    volatile uint32_t SOC28_INT_TRIG:2;                      /* 15:14 SOC28 ADC Interrupt Trigger Select */
    volatile uint32_t SOC29_INT_TRIG:2;                      /* 17:16 SOC29 ADC Interrupt Trigger Select */
    volatile uint32_t SOC30_INT_TRIG:2;                      /* 19:18 SOC30 ADC Interrupt Trigger Select */
    volatile uint32_t SOC31_INT_TRIG:2;                      /* 19:18 SOC31 ADC Interrupt Trigger Select */
};

union ADCINTSOCSEL2_REG {
    volatile uint32_t  all;
    struct  ADCINTSOCSEL2_BITS  bit;
};

struct ADCSOCFLG1_BITS {                 /* bits description */
    volatile uint32_t SOC0_FLAG:1;                       /* 0 SOC0 Start of Conversion Flag */
    volatile uint32_t SOC1_FLAG:1;                       /* 1 SOC1 Start of Conversion Flag */
    volatile uint32_t SOC2_FLAG:1;                       /* 2 SOC2 Start of Conversion Flag */
    volatile uint32_t SOC3_FLAG:1;                       /* 3 SOC3 Start of Conversion Flag */
    volatile uint32_t SOC4_FLAG:1;                       /* 4 SOC4 Start of Conversion Flag */
    volatile uint32_t SOC5_FLAG:1;                       /* 5 SOC5 Start of Conversion Flag */
    volatile uint32_t SOC6_FLAG:1;                       /* 6 SOC6 Start of Conversion Flag */
    volatile uint32_t SOC7_FLAG:1;                       /* 7 SOC7 Start of Conversion Flag */
    volatile uint32_t SOC8_FLAG:1;                       /* 8 SOC8 Start of Conversion Flag */
    volatile uint32_t SOC9_FLAG:1;                       /* 9 SOC9 Start of Conversion Flag */
    volatile uint32_t SOC10_FLAG:1;                      /* 10 SOC10 Start of Conversion Flag */
    volatile uint32_t SOC11_FLAG:1;                      /* 11 SOC11 Start of Conversion Flag */
    volatile uint32_t SOC12_FLAG:1;                      /* 12 SOC12 Start of Conversion Flag */
    volatile uint32_t SOC13_FLAG:1;                      /* 13 SOC13 Start of Conversion Flag */
    volatile uint32_t SOC14_FLAG:1;                      /* 14 SOC14 Start of Conversion Flag */
    volatile uint32_t SOC15_FLAG:1;                      /* 15 SOC15 Start of Conversion Flag */
    volatile uint32_t SOC16_FLAG:1;                      /* 16 SOC16 Start of Conversion Flag */
    volatile uint32_t SOC17_FLAG:1;                      /* 17 SOC17 Start of Conversion Flag */
    volatile uint32_t SOC18_FLAG:1;                      /* 18 SOC18 Start of Conversion Flag */
    volatile uint32_t SOC19_FLAG:1;                      /* 19 SOC19 Start of Conversion Flag */
    volatile uint32_t SOC20_FLAG:1;                      /* 20 SOC20 Start of Conversion Flag */
    volatile uint32_t SOC21_FLAG:1;                      /* 21 SOC21 Start of Conversion Flag */
    volatile uint32_t SOC22_FLAG:1;                      /* 22 SOC22 Start of Conversion Flag */
    volatile uint32_t SOC23_FLAG:1;                      /* 23 SOC23 Start of Conversion Flag */
    volatile uint32_t SOC24_FLAG:1;                      /* 24 SOC24 Start of Conversion Flag */
    volatile uint32_t SOC25_FLAG:1;                      /* 25 SOC25 Start of Conversion Flag */
    volatile uint32_t SOC26_FLAG:1;                      /* 26 SOC26 Start of Conversion Flag */
    volatile uint32_t SOC27_FLAG:1;                      /* 27 SOC27 Start of Conversion Flag */
    volatile uint32_t SOC28_FLAG:1;                      /* 28 SOC28 Start of Conversion Flag */
    volatile uint32_t SOC29_FLAG:1;                      /* 29 SOC29 Start of Conversion Flag */
    volatile uint32_t SOC30_FLAG:1;                      /* 30 SOC30 Start of Conversion Flag */
    volatile uint32_t SOC31_FLAG:1;                      /* 31 SOC31 Start of Conversion Flag */
};

union ADCSOCFLG1_REG {
    volatile uint32_t  all;
    struct  ADCSOCFLG1_BITS  bit;
};

struct ADCSOCFRC1_BITS {                 /* bits description */
    volatile uint32_t SOC0_FORCE_FLAG:1;                       /* 0 SOC0 Force Start of Conversion Bit */
    volatile uint32_t SOC1_FORCE_FLAG:1;                       /* 1 SOC1 Force Start of Conversion Bit */
    volatile uint32_t SOC2_FORCE_FLAG:1;                       /* 2 SOC2 Force Start of Conversion Bit */
    volatile uint32_t SOC3_FORCE_FLAG:1;                       /* 3 SOC3 Force Start of Conversion Bit */
    volatile uint32_t SOC4_FORCE_FLAG:1;                       /* 4 SOC4 Force Start of Conversion Bit */
    volatile uint32_t SOC5_FORCE_FLAG:1;                       /* 5 SOC5 Force Start of Conversion Bit */
    volatile uint32_t SOC6_FORCE_FLAG:1;                       /* 6 SOC6 Force Start of Conversion Bit */
    volatile uint32_t SOC7_FORCE_FLAG:1;                       /* 7 SOC7 Force Start of Conversion Bit */
    volatile uint32_t SOC8_FORCE_FLAG:1;                       /* 8 SOC8 Force Start of Conversion Bit */
    volatile uint32_t SOC9_FORCE_FLAG:1;                       /* 9 SOC9 Force Start of Conversion Bit */
    volatile uint32_t SOC10_FORCE_FLAG:1;                      /* 10 SOC10 Force Start of Conversion Bit */
    volatile uint32_t SOC11_FORCE_FLAG:1;                      /* 11 SOC11 Force Start of Conversion Bit */
    volatile uint32_t SOC12_FORCE_FLAG:1;                      /* 12 SOC12 Force Start of Conversion Bit */
    volatile uint32_t SOC13_FORCE_FLAG:1;                      /* 13 SOC13 Force Start of Conversion Bit */
    volatile uint32_t SOC14_FORCE_FLAG:1;                      /* 14 SOC14 Force Start of Conversion Bit */
    volatile uint32_t SOC15_FORCE_FLAG:1;                      /* 15 SOC15 Force Start of Conversion Bit */
    volatile uint32_t SOC16_FORCE_FLAG:1;                      /* 16 SOC15 Force Start of Conversion Bit */
    volatile uint32_t SOC17_FORCE_FLAG:1;                      /* 17 SOC15 Force Start of Conversion Bit */
    volatile uint32_t SOC18_FORCE_FLAG:1;                      /* 18 SOC15 Force Start of Conversion Bit */
    volatile uint32_t SOC19_FORCE_FLAG:1;                      /* 19 SOC15 Force Start of Conversion Bit */
    volatile uint32_t SOC20_FORCE_FLAG:1;                      /* 20 SOC20 Force Start of Conversion Bit */
    volatile uint32_t SOC21_FORCE_FLAG:1;                      /* 21 SOC21 Force Start of Conversion Bit */
    volatile uint32_t SOC22_FORCE_FLAG:1;                      /* 22 SOC22 Force Start of Conversion Bit */
    volatile uint32_t SOC23_FORCE_FLAG:1;                      /* 23 SOC23 Force Start of Conversion Bit */
    volatile uint32_t SOC24_FORCE_FLAG:1;                      /* 24 SOC24 Force Start of Conversion Bit */
    volatile uint32_t SOC25_FORCE_FLAG:1;                      /* 25 SOC25 Force Start of Conversion Bit */
    volatile uint32_t SOC26_FORCE_FLAG:1;                      /* 26 SOC26 Force Start of Conversion Bit */
    volatile uint32_t SOC27_FORCE_FLAG:1;                      /* 27 SOC27 Force Start of Conversion Bit */
    volatile uint32_t SOC28_FORCE_FLAG:1;                      /* 28 SOC28 Force Start of Conversion Bit */
    volatile uint32_t SOC29_FORCE_FLAG:1;                      /* 29 SOC29 Force Start of Conversion Bit */
    volatile uint32_t SOC30_FORCE_FLAG:1;                      /* 30 SOC30 Force Start of Conversion Bit */
    volatile uint32_t SOC31_FORCE_FLAG:1;                      /* 31 SOC31 Force Start of Conversion Bit */
};

union ADCSOCFRC1_REG {
    volatile uint32_t  all;
    struct  ADCSOCFRC1_BITS  bit;
};

struct ADCSOCOVF1_BITS {                 /* bits description */
    volatile uint32_t SOC0_OVF:1;                       /* 0 SOC0 Start of Conversion Overflow Flag */
    volatile uint32_t SOC1_OVF:1;                       /* 1 SOC1 Start of Conversion Overflow Flag */
    volatile uint32_t SOC2_OVF:1;                       /* 2 SOC2 Start of Conversion Overflow Flag */
    volatile uint32_t SOC3_OVF:1;                       /* 3 SOC3 Start of Conversion Overflow Flag */
    volatile uint32_t SOC4_OVF:1;                       /* 4 SOC4 Start of Conversion Overflow Flag */
    volatile uint32_t SOC5_OVF:1;                       /* 5 SOC5 Start of Conversion Overflow Flag */
    volatile uint32_t SOC6_OVF:1;                       /* 6 SOC6 Start of Conversion Overflow Flag */
    volatile uint32_t SOC7_OVF:1;                       /* 7 SOC7 Start of Conversion Overflow Flag */
    volatile uint32_t SOC8_OVF:1;                       /* 8 SOC8 Start of Conversion Overflow Flag */
    volatile uint32_t SOC9_OVF:1;                       /* 9 SOC9 Start of Conversion Overflow Flag */
    volatile uint32_t SOC10_OVF:1;                      /* 10 SOC10 Start of Conversion Overflow Flag */
    volatile uint32_t SOC11_OVF:1;                      /* 11 SOC11 Start of Conversion Overflow Flag */
    volatile uint32_t SOC12_OVF:1;                      /* 12 SOC12 Start of Conversion Overflow Flag */
    volatile uint32_t SOC13_OVF:1;                      /* 13 SOC13 Start of Conversion Overflow Flag */
    volatile uint32_t SOC14_OVF:1;                      /* 14 SOC14 Start of Conversion Overflow Flag */
    volatile uint32_t SOC15_OVF:1;                      /* 15 SOC15 Start of Conversion Overflow Flag */
    volatile uint32_t SOC16_OVF:1;                      /* 16 SOC12 Start of Conversion Overflow Flag */
    volatile uint32_t SOC17_OVF:1;                      /* 17 SOC13 Start of Conversion Overflow Flag */
    volatile uint32_t SOC18_OVF:1;                      /* 18 SOC14 Start of Conversion Overflow Flag */
    volatile uint32_t SOC19_OVF:1;                      /* 19 SOC15 Start of Conversion Overflow Flag */
    volatile uint32_t SOC20_OVF:1;                      /* 20 SOC20 Start of Conversion Overflow Flag */
    volatile uint32_t SOC21_OVF:1;                      /* 21 SOC21 Start of Conversion Overflow Flag */
    volatile uint32_t SOC22_OVF:1;                      /* 22 SOC22 Start of Conversion Overflow Flag */
    volatile uint32_t SOC23_OVF:1;                      /* 23 SOC23 Start of Conversion Overflow Flag */
    volatile uint32_t SOC24_OVF:1;                      /* 24 SOC24 Start of Conversion Overflow Flag */
    volatile uint32_t SOC25_OVF:1;                      /* 25 SOC25 Start of Conversion Overflow Flag */
    volatile uint32_t SOC26_OVF:1;                      /* 26 SOC26 Start of Conversion Overflow Flag */
    volatile uint32_t SOC27_OVF:1;                      /* 27 SOC27 Start of Conversion Overflow Flag */
    volatile uint32_t SOC28_OVF:1;                      /* 28 SOC28 Start of Conversion Overflow Flag */
    volatile uint32_t SOC29_OVF:1;                      /* 29 SOC29 Start of Conversion Overflow Flag */
    volatile uint32_t SOC30_OVF:1;                      /* 30 SOC30 Start of Conversion Overflow Flag */
    volatile uint32_t SOC31_OVF:1;                      /* 31 SOC31 Start of Conversion Overflow Flag */
};

union ADCSOCOVF1_REG {
    volatile uint32_t  all;
    struct  ADCSOCOVF1_BITS  bit;
};

struct ADCSOCOVFCLR1_BITS {              /* bits description */
    volatile uint32_t SOC0_OVF_CLR:1;                       /* 0 SOC0 Clear Start of Conversion Overflow Bit */
    volatile uint32_t SOC1_OVF_CLR:1;                       /* 1 SOC1 Clear Start of Conversion Overflow Bit */
    volatile uint32_t SOC2_OVF_CLR:1;                       /* 2 SOC2 Clear Start of Conversion Overflow Bit */
    volatile uint32_t SOC3_OVF_CLR:1;                       /* 3 SOC3 Clear Start of Conversion Overflow Bit */
    volatile uint32_t SOC4_OVF_CLR:1;                       /* 4 SOC4 Clear Start of Conversion Overflow Bit */
    volatile uint32_t SOC5_OVF_CLR:1;                       /* 5 SOC5 Clear Start of Conversion Overflow Bit */
    volatile uint32_t SOC6_OVF_CLR:1;                       /* 6 SOC6 Clear Start of Conversion Overflow Bit */
    volatile uint32_t SOC7_OVF_CLR:1;                       /* 7 SOC7 Clear Start of Conversion Overflow Bit */
    volatile uint32_t SOC8_OVF_CLR:1;                       /* 8 SOC8 Clear Start of Conversion Overflow Bit */
    volatile uint32_t SOC9_OVF_CLR:1;                       /* 9 SOC9 Clear Start of Conversion Overflow Bit */
    volatile uint32_t SOC10_OVF_CLR:1;                      /* 10 SOC10 Clear Start of Conversion Overflow Bit */
    volatile uint32_t SOC11_OVF_CLR:1;                      /* 11 SOC11 Clear Start of Conversion Overflow Bit */
    volatile uint32_t SOC12_OVF_CLR:1;                      /* 12 SOC12 Clear Start of Conversion Overflow Bit */
    volatile uint32_t SOC13_OVF_CLR:1;                      /* 13 SOC13 Clear Start of Conversion Overflow Bit */
    volatile uint32_t SOC14_OVF_CLR:1;                      /* 14 SOC14 Clear Start of Conversion Overflow Bit */
    volatile uint32_t SOC15_OVF_CLR:1;                      /* 15 SOC15 Clear Start of Conversion Overflow Bit */
    volatile uint32_t SOC16_OVF_CLR:1;                      /* 16 SOC12 Clear Start of Conversion Overflow Bit */
    volatile uint32_t SOC17_OVF_CLR:1;                      /* 17 SOC13 Clear Start of Conversion Overflow Bit */
    volatile uint32_t SOC18_OVF_CLR:1;                      /* 18 SOC14 Clear Start of Conversion Overflow Bit */
    volatile uint32_t SOC19_OVF_CLR:1;                      /* 19 SOC15 Clear Start of Conversion Overflow Bit */
    volatile uint32_t SOC20_OVF_CLR:1;                       /* 20 SOC20 Clear Start of Conversion Overflow Bit */
    volatile uint32_t SOC21_OVF_CLR:1;                       /* 21 SOC21 Clear Start of Conversion Overflow Bit */
    volatile uint32_t SOC22_OVF_CLR:1;                       /* 22 SOC22 Clear Start of Conversion Overflow Bit */
    volatile uint32_t SOC23_OVF_CLR:1;                       /* 23 SOC23 Clear Start of Conversion Overflow Bit */
    volatile uint32_t SOC24_OVF_CLR:1;                       /* 24 SOC24 Clear Start of Conversion Overflow Bit */
    volatile uint32_t SOC25_OVF_CLR:1;                       /* 25 SOC25 Clear Start of Conversion Overflow Bit */
    volatile uint32_t SOC26_OVF_CLR:1;                       /* 26 SOC26 Clear Start of Conversion Overflow Bit */
    volatile uint32_t SOC27_OVF_CLR:1;                       /* 27 SOC27 Clear Start of Conversion Overflow Bit */
    volatile uint32_t SOC28_OVF_CLR:1;                       /* 28 SOC28 Clear Start of Conversion Overflow Bit */
    volatile uint32_t SOC29_OVF_CLR:1;                       /* 29 SOC29 Clear Start of Conversion Overflow Bit */
    volatile uint32_t SOC30_OVF_CLR:1;                       /* 30 SOC30 Clear Start of Conversion Overflow Bit */
    volatile uint32_t SOC31_OVF_CLR:1;                       /* 31 SOC31 Clear Start of Conversion Overflow Bit */
};

union ADCSOCOVFCLR1_REG {
    volatile uint32_t  all;
    struct  ADCSOCOVFCLR1_BITS  bit;
};

struct ADCSOC0CTL_BITS {                 /* bits description */
    volatile uint32_t ACQPS:9;                      /* 8:0 SOC0 Acquisition Prescale */
    volatile uint32_t rsvd1:6;                      /* 14:9 Reserved */
    volatile uint32_t CHSEL:5;                      /* 19:15 SOC0 Channel Select */
    volatile uint32_t TRIGSEL:7;                    /* 26:20 SOC0 Trigger Source Select */
    volatile uint32_t rsvd2:1;                      /* 27 Reserved */
    volatile uint32_t EXTCHSEL:4;                   /* 31:28 Reserved */
};

union ADCSOC0CTL_REG {
    volatile uint32_t  all;
    struct  ADCSOC0CTL_BITS  bit;
};

struct ADCSOC1CTL_BITS {                 /* bits description */
    volatile uint32_t ACQPS:9;                      /* 8:0 SOC1 Acquisition Prescale */
    volatile uint32_t rsvd1:6;                      /* 14:9 Reserved */
    volatile uint32_t CHSEL:5;                      /* 19:15 SOC1 Channel Select */
    volatile uint32_t TRIGSEL:7;                    /* 26:20 SOC1 Trigger Source Select */
    volatile uint32_t rsvd2:1;                      /* 27 Reserved */
    volatile uint32_t EXTCHSEL:4;                   /* 31:28 Reserved */
};

union ADCSOC1CTL_REG {
    volatile uint32_t  all;
    struct  ADCSOC1CTL_BITS  bit;
};

struct ADCSOC2CTL_BITS {                 /* bits description */
    volatile uint32_t ACQPS:9;                      /* 8:0 SOC2 Acquisition Prescale */
    volatile uint32_t rsvd1:6;                      /* 14:9 Reserved */
    volatile uint32_t CHSEL:5;                      /* 19:15 SOC2 Channel Select */
    volatile uint32_t TRIGSEL:7;                    /* 26:20 SOC2 Trigger Source Select */
    volatile uint32_t rsvd2:1;                      /* 27 Reserved */
    volatile uint32_t EXTCHSEL:4;                   /* 31:28 Reserved */
};

union ADCSOC2CTL_REG {
    volatile uint32_t  all;
    struct  ADCSOC2CTL_BITS  bit;
};

struct ADCSOC3CTL_BITS {                 /* bits description */
    volatile uint32_t ACQPS:9;                      /* 8:0 SOC3 Acquisition Prescale */
    volatile uint32_t rsvd1:6;                      /* 14:9 Reserved */
    volatile uint32_t CHSEL:5;                      /* 19:15 SOC3 Channel Select */
    volatile uint32_t TRIGSEL:7;                    /* 26:20 SOC3 Trigger Source Select */
    volatile uint32_t rsvd2:1;                      /* 27 Reserved */
    volatile uint32_t EXTCHSEL:4;                   /* 31:28 Reserved */
};

union ADCSOC3CTL_REG {
    volatile uint32_t  all;
    struct  ADCSOC3CTL_BITS  bit;
};

struct ADCSOC4CTL_BITS {                 /* bits description */
    volatile uint32_t ACQPS:9;                      /* 8:0 SOC4 Acquisition Prescale */
    volatile uint32_t rsvd1:6;                      /* 14:9 Reserved */
    volatile uint32_t CHSEL:5;                      /* 19:15 SOC4 Channel Select */
    volatile uint32_t TRIGSEL:7;                    /* 26:20 SOC4 Trigger Source Select */
    volatile uint32_t rsvd2:1;                      /* 27 Reserved */
    volatile uint32_t EXTCHSEL:4;                   /* 31:28 Reserved */
};

union ADCSOC4CTL_REG {
    volatile uint32_t  all;
    struct  ADCSOC4CTL_BITS  bit;
};

struct ADCSOC5CTL_BITS {                 /* bits description */
    volatile uint32_t ACQPS:9;                      /* 8:0 SOC5 Acquisition Prescale */
    volatile uint32_t rsvd1:6;                      /* 14:9 Reserved */
    volatile uint32_t CHSEL:5;                      /* 19:15 SOC5 Channel Select */
    volatile uint32_t TRIGSEL:7;                    /* 26:20 SOC5 Trigger Source Select */
    volatile uint32_t rsvd2:1;                      /* 27 Reserved */
    volatile uint32_t EXTCHSEL:4;                   /* 31:28 Reserved */
};

union ADCSOC5CTL_REG {
    volatile uint32_t  all;
    struct  ADCSOC5CTL_BITS  bit;
};

struct ADCSOC6CTL_BITS {                 /* bits description */
    volatile uint32_t ACQPS:9;                      /* 8:0 SOC6 Acquisition Prescale */
    volatile uint32_t rsvd1:6;                      /* 14:9 Reserved */
    volatile uint32_t CHSEL:5;                      /* 19:15 SOC6 Channel Select */
    volatile uint32_t TRIGSEL:7;                    /* 26:20 SOC6 Trigger Source Select */
    volatile uint32_t rsvd2:1;                      /* 27 Reserved */
    volatile uint32_t EXTCHSEL:4;                   /* 31:28 Reserved */
};

union ADCSOC6CTL_REG {
    volatile uint32_t  all;
    struct  ADCSOC6CTL_BITS  bit;
};

struct ADCSOC7CTL_BITS {                 /* bits description */
    volatile uint32_t ACQPS:9;                      /* 8:0 SOC7 Acquisition Prescale */
    volatile uint32_t rsvd1:6;                      /* 14:9 Reserved */
    volatile uint32_t CHSEL:5;                      /* 19:15 SOC7 Channel Select */
    volatile uint32_t TRIGSEL:7;                    /* 26:20 SOC7 Trigger Source Select */
    volatile uint32_t rsvd2:1;                      /* 27 Reserved */
    volatile uint32_t EXTCHSEL:4;                   /* 31:28 Reserved */
};

union ADCSOC7CTL_REG {
    volatile uint32_t  all;
    struct  ADCSOC7CTL_BITS  bit;
};

struct ADCSOC8CTL_BITS {                 /* bits description */
    volatile uint32_t ACQPS:9;                      /* 8:0 SOC8 Acquisition Prescale */
    volatile uint32_t rsvd1:6;                      /* 14:9 Reserved */
    volatile uint32_t CHSEL:5;                      /* 19:15 SOC8 Channel Select */
    volatile uint32_t TRIGSEL:7;                    /* 26:20 SOC8 Trigger Source Select */
    volatile uint32_t rsvd2:1;                      /* 27 Reserved */
    volatile uint32_t EXTCHSEL:4;                   /* 31:28 Reserved */
};

union ADCSOC8CTL_REG {
    volatile uint32_t  all;
    struct  ADCSOC8CTL_BITS  bit;
};

struct ADCSOC9CTL_BITS {                 /* bits description */
    volatile uint32_t ACQPS:9;                      /* 8:0 SOC9 Acquisition Prescale */
    volatile uint32_t rsvd1:6;                      /* 14:9 Reserved */
    volatile uint32_t CHSEL:5;                      /* 19:15 SOC9 Channel Select */
    volatile uint32_t TRIGSEL:7;                    /* 26:20 SOC9 Trigger Source Select */
    volatile uint32_t rsvd2:1;                      /* 27 Reserved */
    volatile uint32_t EXTCHSEL:4;                   /* 31:28 Reserved */
};

union ADCSOC9CTL_REG {
    volatile uint32_t  all;
    struct  ADCSOC9CTL_BITS  bit;
};

struct ADCSOC10CTL_BITS {                /* bits description */
    volatile uint32_t ACQPS:9;                      /* 8:0 SOC10 Acquisition Prescale */
    volatile uint32_t rsvd1:6;                      /* 14:9 Reserved */
    volatile uint32_t CHSEL:5;                      /* 19:15 SOC10 Channel Select */
    volatile uint32_t TRIGSEL:7;                    /* 26:20 SOC10 Trigger Source Select */
    volatile uint32_t rsvd2:1;                      /* 27 Reserved */
    volatile uint32_t EXTCHSEL:4;                   /* 31:28 Reserved */
};

union ADCSOC10CTL_REG {
    volatile uint32_t  all;
    struct  ADCSOC10CTL_BITS  bit;
};

struct ADCSOC11CTL_BITS {                /* bits description */
    volatile uint32_t ACQPS:9;                      /* 8:0 SOC11 Acquisition Prescale */
    volatile uint32_t rsvd1:6;                      /* 14:9 Reserved */
    volatile uint32_t CHSEL:5;                      /* 19:15 SOC11 Channel Select */
    volatile uint32_t TRIGSEL:7;                    /* 26:20 SOC11 Trigger Source Select */
    volatile uint32_t rsvd2:1;                      /* 27 Reserved */
    volatile uint32_t EXTCHSEL:4;                   /* 31:28 Reserved */
};

union ADCSOC11CTL_REG {
    volatile uint32_t  all;
    struct  ADCSOC11CTL_BITS  bit;
};

struct ADCSOC12CTL_BITS {                /* bits description */
    volatile uint32_t ACQPS:9;                      /* 8:0 SOC12 Acquisition Prescale */
    volatile uint32_t rsvd1:6;                      /* 14:9 Reserved */
    volatile uint32_t CHSEL:5;                      /* 19:15 SOC12 Channel Select */
    volatile uint32_t TRIGSEL:7;                    /* 26:20 SOC12 Trigger Source Select */
    volatile uint32_t rsvd2:1;                      /* 27 Reserved */
    volatile uint32_t EXTCHSEL:4;                   /* 31:28 Reserved */
};

union ADCSOC12CTL_REG {
    volatile uint32_t  all;
    struct  ADCSOC12CTL_BITS  bit;
};

struct ADCSOC13CTL_BITS {                /* bits description */
    volatile uint32_t ACQPS:9;                      /* 8:0 SOC13 Acquisition Prescale */
    volatile uint32_t rsvd1:6;                      /* 14:9 Reserved */
    volatile uint32_t CHSEL:5;                      /* 19:15 SOC13 Channel Select */
    volatile uint32_t TRIGSEL:7;                    /* 26:20 SOC13 Trigger Source Select */
    volatile uint32_t rsvd2:1;                      /* 27 Reserved */
    volatile uint32_t EXTCHSEL:4;                   /* 31:28 Reserved */
};

union ADCSOC13CTL_REG {
    volatile uint32_t  all;
    struct  ADCSOC13CTL_BITS  bit;
};

struct ADCSOC14CTL_BITS {                /* bits description */
    volatile uint32_t ACQPS:9;                      /* 8:0 SOC14 Acquisition Prescale */
    volatile uint32_t rsvd1:6;                      /* 14:9 Reserved */
    volatile uint32_t CHSEL:5;                      /* 19:15 SOC14 Channel Select */
    volatile uint32_t TRIGSEL:7;                    /* 26:20 SOC14 Trigger Source Select */
    volatile uint32_t rsvd2:1;                      /* 27 Reserved */
    volatile uint32_t EXTCHSEL:4;                   /* 31:28 Reserved */
};

union ADCSOC14CTL_REG {
    volatile uint32_t  all;
    struct  ADCSOC14CTL_BITS  bit;
};

struct ADCSOC15CTL_BITS {                /* bits description */
    volatile uint32_t ACQPS:9;                      /* 8:0 SOC15 Acquisition Prescale */
    volatile uint32_t rsvd1:6;                      /* 14:9 Reserved */
    volatile uint32_t CHSEL:5;                      /* 19:15 SOC15 Channel Select */
    volatile uint32_t TRIGSEL:7;                    /* 26:20 SOC15 Trigger Source Select */
    volatile uint32_t rsvd2:1;                      /* 27 Reserved */
    volatile uint32_t EXTCHSEL:4;                   /* 31:28 Reserved */
};

union ADCSOC15CTL_REG {
    volatile uint32_t  all;
    struct  ADCSOC15CTL_BITS  bit;
};

struct ADCSOC16CTL_BITS {                /* bits description */
    volatile uint32_t ACQPS:9;                      /* 8:0 SOC16 Acquisition Prescale */
    volatile uint32_t rsvd1:6;                      /* 14:9 Reserved */
    volatile uint32_t CHSEL:5;                      /* 19:15 SOC16 Channel Select */
    volatile uint32_t TRIGSEL:7;                    /* 26:20 SOC16 Trigger Source Select */
    volatile uint32_t rsvd2:1;                      /* 27 Reserved */
    volatile uint32_t EXTCHSEL:4;                   /* 31:28 Reserved */
};

union ADCSOC16CTL_REG {
    volatile uint32_t  all;
    struct  ADCSOC16CTL_BITS  bit;
};

struct ADCSOC17CTL_BITS {                /* bits description */
    volatile uint32_t ACQPS:9;                      /* 8:0 SOC17 Acquisition Prescale */
    volatile uint32_t rsvd1:6;                      /* 14:9 Reserved */
    volatile uint32_t CHSEL:5;                      /* 19:15 SOC17 Channel Select */
    volatile uint32_t TRIGSEL:7;                    /* 26:20 SOC17 Trigger Source Select */
    volatile uint32_t rsvd2:1;                      /* 27 Reserved */
    volatile uint32_t EXTCHSEL:4;                   /* 31:28 Reserved */
};

union ADCSOC17CTL_REG {
    volatile uint32_t  all;
    struct  ADCSOC17CTL_BITS  bit;
};

struct ADCSOC18CTL_BITS {                /* bits description */
    volatile uint32_t ACQPS:9;                      /* 8:0 SOC18 Acquisition Prescale */
    volatile uint32_t rsvd1:6;                      /* 14:9 Reserved */
    volatile uint32_t CHSEL:5;                      /* 19:15 SOC18 Channel Select */
    volatile uint32_t TRIGSEL:7;                    /* 26:20 SOC18 Trigger Source Select */
    volatile uint32_t rsvd2:1;                      /* 27 Reserved */
    volatile uint32_t EXTCHSEL:4;                   /* 31:28 Reserved */
};

union ADCSOC18CTL_REG {
    volatile uint32_t  all;
    struct  ADCSOC18CTL_BITS  bit;
};

struct ADCSOC19CTL_BITS {                /* bits description */
    volatile uint32_t ACQPS:9;                      /* 8:0 SOC19 Acquisition Prescale */
    volatile uint32_t rsvd1:6;                      /* 14:9 Reserved */
    volatile uint32_t CHSEL:5;                      /* 19:15 SOC19 Channel Select */
    volatile uint32_t TRIGSEL:7;                    /* 26:20 SOC19 Trigger Source Select */
    volatile uint32_t rsvd2:1;                      /* 27 Reserved */
    volatile uint32_t EXTCHSEL:4;                   /* 31:28 Reserved */
};

union ADCSOC19CTL_REG {
    volatile uint32_t  all;
    struct  ADCSOC19CTL_BITS  bit;
};

struct ADCEVTSTAT_BITS {                 /* bits description */
    volatile uint32_t PPB1_TRIPHI_FLAG:1;                 /* 0 Post Processing Block 1 Trip High Flag */
    volatile uint32_t PPB1_TRIPLO_FLAG:1;                 /* 1 Post Processing Block 1 Trip Low Flag */
    volatile uint32_t PPB1_ZERO_FLAG:1;                   /* 2 Post Processing Block 1 Zero Crossing Flag */
    volatile uint32_t rsvd1:1;                            /* 3 Reserved */
    volatile uint32_t PPB2_TRIPHI_FLAG:1;                 /* 4 Post Processing Block 2 Trip High Flag */
    volatile uint32_t PPB2_TRIPLO_FLAG:1;                 /* 5 Post Processing Block 2 Trip Low Flag */
    volatile uint32_t PPB2_ZERO_FLAG:1;                   /* 6 Post Processing Block 2 Zero Crossing Flag */
    volatile uint32_t rsvd2:1;                            /* 7 Reserved */
    volatile uint32_t PPB3_TRIPHI_FLAG:1;                 /* 8 Post Processing Block 3 Trip High Flag */
    volatile uint32_t PPB3_TRIPLO_FLAG:1;                 /* 9 Post Processing Block 3 Trip Low Flag */
    volatile uint32_t PPB3_ZERO_FLAG:1;                   /* 10 Post Processing Block 3 Zero Crossing Flag */
    volatile uint32_t rsvd3:1;                            /* 11 Reserved */
    volatile uint32_t PPB4_TRIPHI_FLAG:1;                 /* 12 Post Processing Block 4 Trip High Flag */
    volatile uint32_t PPB4_TRIPLO_FLAG:1;                 /* 13 Post Processing Block 4 Trip Low Flag */
    volatile uint32_t PPB4_ZERO_FLAG:1;                   /* 14 Post Processing Block 4 Zero Crossing Flag */
    volatile uint32_t rsvd4:17;                           /* 31:15 Reserved */
};

union ADCEVTSTAT_REG {
    volatile uint32_t  all;
    struct  ADCEVTSTAT_BITS  bit;
};

struct ADCEVTCLR_BITS {                  /* bits description */
    volatile uint32_t PPB1_TRIPHI_FLAG_CLR:1;                 /* 0 Post Processing Block 1 Trip High Clear */
    volatile uint32_t PPB1_TRIPLO_FLAG_CLR:1;                 /* 1 Post Processing Block 1 Trip Low Clear */
    volatile uint32_t PPB1_ZERO_FLAG_CLR:1;                   /* 2 Post Processing Block 1 Zero Crossing Clear */
    volatile uint32_t rsvd1:1;                                /* 3 Reserved */
    volatile uint32_t PPB2_TRIPHI_FLAG_CLR:1;                 /* 4 Post Processing Block 2 Trip High Clear */
    volatile uint32_t PPB2_TRIPLO_FLAG_CLR:1;                 /* 5 Post Processing Block 2 Trip Low Clear */
    volatile uint32_t PPB2_ZERO_FLAG_CLR:1;                   /* 6 Post Processing Block 2 Zero Crossing Clear */
    volatile uint32_t rsvd2:1;                                /* 7 Reserved */
    volatile uint32_t PPB3_TRIPHI_FLAG_CLR:1;                 /* 8 Post Processing Block 3 Trip High Clear */
    volatile uint32_t PPB3_TRIPLO_FLAG_CLR:1;                 /* 9 Post Processing Block 3 Trip Low Clear */
    volatile uint32_t PPB3_ZERO_FLAG_CLR:1;                   /* 10 Post Processing Block 3 Zero Crossing Clear */
    volatile uint32_t rsvd3:1;                                /* 11 Reserved */
    volatile uint32_t PPB4_TRIPHI_FLAG_CLR:1;                 /* 12 Post Processing Block 4 Trip High Clear */
    volatile uint32_t PPB4_TRIPLO_FLAG_CLR:1;                 /* 13 Post Processing Block 4 Trip Low Clear */
    volatile uint32_t PPB4_ZERO_FLAG_CLR:1;                   /* 14 Post Processing Block 4 Zero Crossing Clear */
    volatile uint32_t rsvd4:17;                               /* 31:15 Reserved */
};

union ADCEVTCLR_REG {
    volatile uint32_t  all;
    struct  ADCEVTCLR_BITS  bit;
};

struct ADCEVTSEL_BITS {                  /* bits description */
    volatile uint32_t PPB1_TRIPHI_SEL:1;                 /* 0 Post Processing Block 1 Trip High Event Enable */
    volatile uint32_t PPB1_TRIPLO_SEL:1;                 /* 1 Post Processing Block 1 Trip Low Event Enable */
    volatile uint32_t PPB1_ZERO_SEL:1;                   /* 2 Post Processing Block 1 Zero Crossing Event Enable */
    volatile uint32_t rsvd1:1;                           /* 3 Reserved */
    volatile uint32_t PPB2_TRIPHI_SEL:1;                 /* 4 Post Processing Block 2 Trip High Event Enable */
    volatile uint32_t PPB2_TRIPLO_SEL:1;                 /* 5 Post Processing Block 2 Trip Low Event Enable */
    volatile uint32_t PPB2_ZERO_SEL:1;                   /* 6 Post Processing Block 2 Zero Crossing Event Enable */
    volatile uint32_t rsvd2:1;                           /* 7 Reserved */
    volatile uint32_t PPB3_TRIPHI_SEL:1;                 /* 8 Post Processing Block 3 Trip High Event Enable */
    volatile uint32_t PPB3_TRIPLO_SEL:1;                 /* 9 Post Processing Block 3 Trip Low Event Enable */
    volatile uint32_t PPB3_ZERO_SEL:1;                   /* 10 Post Processing Block 3 Zero Crossing Event Enable */
    volatile uint32_t rsvd3:1;                           /* 11 Reserved */
    volatile uint32_t PPB4_TRIPHI_SEL:1;                 /* 12 Post Processing Block 4 Trip High Event Enable */
    volatile uint32_t PPB4_TRIPLO_SEL:1;                 /* 13 Post Processing Block 4 Trip Low Event Enable */
    volatile uint32_t PPB4_ZERO_SEL:1;                   /* 14 Post Processing Block 4 Zero Crossing Event Enable */
    volatile uint32_t rsvd4:17;                          /* 31:15 Reserved */
};

union ADCEVTSEL_REG {
    volatile uint32_t  all;
    struct  ADCEVTSEL_BITS  bit;
};

struct ADCEVTINTSEL_BITS {               /* bits description */
    volatile uint32_t PPB1_TRIPHI_INTSEL:1;                 /* 0 Post Processing Block 1 Trip High Interrupt Enable */
    volatile uint32_t PPB1_TRIPLO_INTSEL:1;                 /* 1 Post Processing Block 1 Trip Low Interrupt Enable */
    volatile uint32_t PPB1_ZERO_INTSEL:1;                   /* 2 Post Processing Block 1 Zero Crossing Interrupt Enable */
    volatile uint32_t rsvd1:1;                              /* 3 Reserved */
    volatile uint32_t PPB2_TRIPHI_INTSEL:1;                 /* 4 Post Processing Block 2 Trip High Interrupt Enable */
    volatile uint32_t PPB2_TRIPLO_INTSEL:1;                 /* 5 Post Processing Block 2 Trip Low Interrupt Enable */
    volatile uint32_t PPB2_ZERO_INTSEL:1;                   /* 6 Post Processing Block 2 Zero Crossing Interrupt Enable */
    volatile uint32_t rsvd2:1;                              /* 7 Reserved */
    volatile uint32_t PPB3_TRIPHI_INTSEL:1;                 /* 8 Post Processing Block 3 Trip High Interrupt Enable */
    volatile uint32_t PPB3_TRIPLO_INTSEL:1;                 /* 9 Post Processing Block 3 Trip Low Interrupt Enable */
    volatile uint32_t PPB3_ZERO_INTSEL:1;                   /* 10 Post Processing Block 3 Zero Crossing Interrupt Enable */
    volatile uint32_t rsvd3:1;                              /* 11 Reserved */
    volatile uint32_t PPB4_TRIPHI_INTSEL:1;                 /* 12 Post Processing Block 4 Trip High Interrupt Enable */
    volatile uint32_t PPB4_TRIPLO_INTSEL:1;                 /* 13 Post Processing Block 4 Trip Low Interrupt Enable */
    volatile uint32_t PPB4_ZERO_INTSEL:1;                   /* 14 Post Processing Block 4 Zero Crossing Interrupt Enable */
    volatile uint32_t rsvd4:17;                             /* 31:15 Reserved */
};

union ADCEVTINTSEL_REG {
    volatile uint32_t  all;
    struct  ADCEVTINTSEL_BITS  bit;
};

struct ADCTRIMPN_BITS {                /* bits description */
    volatile uint32_t rsvd1:8;                      /* 7:0 Reserved */
    volatile uint32_t OFFSET:6;                     /* 13:8 ADC Offset Trim */
    volatile uint32_t rsvd2:18;                     /* 31:14 Reserved */
};

union ADCTRIMPN_REG {
    volatile uint32_t  all;
    struct  ADCTRIMPN_BITS  bit;
};

struct ADCCOUNTER_BITS {                 /* bits description */
    volatile uint32_t FREECOUNT:12;                 /* 11:0 ADC Free Running Counter Value */
    volatile uint32_t rsvd1:20;                      /* 31:12 Reserved */
};

union ADCCOUNTER_REG {
    volatile uint32_t  all;
    struct  ADCCOUNTER_BITS  bit;
};

struct ADCANACTL_BITS {                     /* bits description */
    volatile uint32_t REG_BK:8;                     /* 7:0 Reserved */
    volatile uint32_t SGAIN:2;                      /* 9:8 ADC Chanel Input Voltage Gain */
    volatile uint32_t MUXSEL:1;                     /* 10 Reserved */
    volatile uint32_t rsvd1:1;                      /* 11 Reserved */
    volatile uint32_t GAIN_CMPSS:1;                 /* 12 Inner Delay Time Choose */
    volatile uint32_t SDIF:1;                       /* 13 Input Single-Ended/Differential Input Select */
    volatile uint32_t rsvd2:2;                      /* 15:14 Reserved */
    volatile uint32_t RSTN_MODE:1;                  /* 16 Reset signal mode for the ADC */
    volatile uint32_t RSTN:1;                       /* 17 ware-controlled analog AD reset signal ADC _ RSTN. */
    volatile uint32_t rsvd3:3;                      /* 20:18 Reserved */
    volatile uint32_t TS_EN:2;                      /* 21 Enable of temperature sensor */
    volatile uint32_t rsvd4:2;                      /* 23:22 Reserved */
    volatile uint32_t OSDET:3;                      /* 26:24 Enable of temperature sensor */
    volatile uint32_t rsvd6:5;                      /* 31:27 Reserved */
};

union ADCANACTL_REG {
    volatile uint32_t  all;
    struct  ADCANACTL_BITS  bit;
};

struct ADCANATRIM_BITS {                 /* bits description */
    volatile uint32_t DISH:1;                       /* 0 ADC Opens and Shorts Detect Configuration */
    volatile uint32_t rsvd1:31;                     /* 31:1 Reserved */
};

union ADCANATRIM_REG {
    volatile uint32_t  all;
    struct  ADCANATRIM_BITS  bit;
};

struct ADCPPB1CONFIG_BITS {              /* bits description */
    volatile uint32_t PPB1_CONFIG:5;                     /* 4:0 ADC Post Processing Block 1 Configuration */
    volatile uint32_t PPB1_TWOSCOMPEN:1;                 /* 5 ADC Post Processing Block 1 Two's Complement Enable */
    volatile uint32_t PPB1_CBCEN:1;                      /* 6 Cycle By Cycle Enable */
    volatile uint32_t PPB1_ABSEN:1;                      /* 7  */
    volatile uint32_t rsvd1:24;                          /* 31:8 Reserved */
};

union ADCPPB1CONFIG_REG {
    volatile uint32_t  all;
    struct  ADCPPB1CONFIG_BITS  bit;
};

struct ADCPPB1STAMP_BITS {               /* bits description */
    volatile uint32_t PPB1_DLYSTAMP:12;                  /* 11:0 ADC Post Processing Block 1 Delay Time Stamp */
    volatile uint32_t rsvd1:20;                          /* 31:12 Reserved */
};

union ADCPPB1STAMP_REG {
    volatile uint32_t  all;
    struct  ADCPPB1STAMP_BITS  bit;
};

struct ADCPPB1OFFCAL_BITS {              /* bits description */
    volatile uint32_t PPB1_OFFCAL:10;                    /* 9:0 ADC Post Processing Block 1 Offset Correction */
    volatile uint32_t rsvd1:22;                          /* 31:10 Reserved */
};

union ADCPPB1OFFCAL_REG {
    volatile uint32_t  all;
    struct  ADCPPB1OFFCAL_BITS  bit;
};

struct ADCPPB1OFFREF_BITS {              /* bits description */
    volatile uint32_t PPB1_OFFREF:12;                    /* 11:0 ADC PPB1 Offset Calibration */
    volatile uint32_t rsvd1:20;                          /* 31:12 Reserved */
};

union ADCPPB1OFFREF_REG {
    volatile uint32_t  all;
    struct  ADCPPB1OFFREF_BITS  bit;
};

struct ADCPPB1TRIPHI_BITS {              /* bits description */
    volatile uint32_t LIMITHI:24;                   /* 23:0 ADC Post Processing Block 1 Trip High Limit */
    volatile uint32_t rsvd1:8;                      /* 31:24 Reserved */
};

union ADCPPB1TRIPHI_REG {
    volatile uint32_t  all;
    struct  ADCPPB1TRIPHI_BITS  bit;
};

struct ADCPPB1TRIPLO_BITS {              /* bits description */
    volatile uint32_t LIMITLO:12;                   /* 11:0 ADC Post Processing Block 1 Trip Low Limit */
    volatile uint32_t LSIGN:1;                      /* 12 Low Limit Sign Bit */
    volatile uint32_t rsvd1:6;                      /* 18:13 Reserved */
    volatile uint32_t LIMITLO2EN:1;                 /* 19 Reserved */
    volatile uint32_t PPB1_REQSTAMP:12;             /* 31:20 ADC Post Processing Block 1 Request Time Stamp */
};

union ADCPPB1TRIPLO_REG {
    volatile uint32_t  all;
    struct  ADCPPB1TRIPLO_BITS  bit;
};

struct ADCPPB2CONFIG_BITS {              /* bits description */
    volatile uint32_t PPB2_CONFIG:5;                     /* 4:0 ADC Post Processing Block 2 Configuration */
    volatile uint32_t PPB2_TWOSCOMPEN:1;                 /* 5 ADC Post Processing Block 2 Two's Complement Enable */
    volatile uint32_t PPB2_CBCEN:1;                      /* 6 Cycle By Cycle Enable */
    volatile uint32_t PPB1_ABSEN:1;                      /* 7  */
    volatile uint32_t rsvd1:24;                          /* 31:8 Reserved */
};

union ADCPPB2CONFIG_REG {
    volatile uint32_t  all;
    struct  ADCPPB2CONFIG_BITS  bit;
};

struct ADCPPB2STAMP_BITS {               /* bits description */
    volatile uint32_t PPB2_DLYSTAMP:12;                  /* 11:0 ADC Post Processing Block 2 Delay Time Stamp */
    volatile uint32_t rsvd1:20;                          /* 31:12 Reserved */
};

union ADCPPB2STAMP_REG {
    volatile uint32_t  all;
    struct  ADCPPB2STAMP_BITS  bit;
};

struct ADCPPB2OFFCAL_BITS {              /* bits description */
    volatile uint32_t PPB2_OFFCAL:10;                    /* 9:0 ADC Post Processing Block 2 Offset Correction */
    volatile uint32_t rsvd1:22;                          /* 31:10 Reserved */
};

union ADCPPB2OFFCAL_REG {
    volatile uint32_t  all;
    struct  ADCPPB2OFFCAL_BITS  bit;
};

struct ADCPPB2OFFREF_BITS {              /* bits description */
    volatile uint32_t PPB2_OFFREF:12;                    /* 11:0 ADC PPB2 Offset Calibration */
    volatile uint32_t rsvd1:20;                          /* 31:12 Reserved */
};

union ADCPPB2OFFREF_REG {
    volatile uint32_t  all;
    struct  ADCPPB2OFFREF_BITS  bit;
};

struct ADCPPB2TRIPHI_BITS {              /* bits description */
    volatile uint32_t LIMITHI:24;                   /* 23:0 ADC Post Processing Block 2 Trip High Limit */
    volatile uint32_t rsvd1:8;                      /* 31:24 Reserved */
};

union ADCPPB2TRIPHI_REG {
    volatile uint32_t  all;
    struct  ADCPPB2TRIPHI_BITS  bit;
};

struct ADCPPB2TRIPLO_BITS {              /* bits description */
    volatile uint32_t LIMITLO:12;                   /* 11:0 ADC Post Processing Block 1 Trip Low Limit */
    volatile uint32_t LSIGN:1;                      /* 12 Low Limit Sign Bit */
    volatile uint32_t rsvd1:6;                      /* 18:13 Reserved */
    volatile uint32_t LIMITLO2EN:1;                 /* 19 Reserved */
    volatile uint32_t PPB1_REQSTAMP:12;             /* 31:20 ADC Post Processing Block 1 Request Time Stamp */
};

union ADCPPB2TRIPLO_REG {
    volatile uint32_t  all;
    struct  ADCPPB2TRIPLO_BITS  bit;
};

struct ADCPPB3CONFIG_BITS {              /* bits description */
    volatile uint32_t PPB3_CONFIG:5;                     /* 4:0 ADC Post Processing Block 3 Configuration */
    volatile uint32_t PPB3_TWOSCOMPEN:1;                 /* 5 ADC Post Processing Block 3 Two's Complement Enable */
    volatile uint32_t PPB3_CBCEN:1;                      /* 6 Cycle By Cycle Enable */
    volatile uint32_t PPB3_ABSEN:1;                      /* 7  */
    volatile uint32_t rsvd1:24;                          /* 31:8 Reserved */
};

union ADCPPB3CONFIG_REG {
    volatile uint32_t  all;
    struct  ADCPPB3CONFIG_BITS  bit;
};

struct ADCPPB3STAMP_BITS {               /* bits description */
    volatile uint32_t PPB3_DLYSTAMP:12;                  /* 11:0 ADC Post Processing Block 3 Delay Time Stamp */
    volatile uint32_t rsvd1:20;                          /* 31:12 Reserved */
};

union ADCPPB3STAMP_REG {
    volatile uint32_t  all;
    struct  ADCPPB3STAMP_BITS  bit;
};

struct ADCPPB3OFFCAL_BITS {              /* bits description */
    volatile uint32_t PPB3_OFFCAL:10;                    /* 9:0 ADC Post Processing Block 3 Offset Correction */
    volatile uint32_t rsvd1:22;                          /* 31:10 Reserved */
};

union ADCPPB3OFFCAL_REG {
    volatile uint32_t  all;
    struct  ADCPPB3OFFCAL_BITS  bit;
};

struct ADCPPB3OFFREF_BITS {              /* bits description */
    volatile uint32_t PPB3_OFFREF:12;                    /* 11:0 ADC PPB3 Offset Calibration */
    volatile uint32_t rsvd1:20;                          /* 31:12 Reserved */
};

union ADCPPB3OFFREF_REG {
    volatile uint32_t  all;
    struct  ADCPPB3OFFREF_BITS  bit;
};

struct ADCPPB3TRIPHI_BITS {              /* bits description */
    volatile uint32_t LIMITHI:24;                   /* 23:0 ADC Post Processing Block 3 Trip High Limit */
    volatile uint32_t rsvd1:8;                      /* 31:24 Reserved */
};

union ADCPPB3TRIPHI_REG {
    volatile uint32_t  all;
    struct  ADCPPB3TRIPHI_BITS  bit;
};

struct ADCPPB3TRIPLO_BITS {              /* bits description */
    volatile uint32_t LIMITLO:12;                   /* 11:0 ADC Post Processing Block 1 Trip Low Limit */
    volatile uint32_t LSIGN:1;                      /* 12 Low Limit Sign Bit */
    volatile uint32_t rsvd1:6;                      /* 18:13 Reserved */
    volatile uint32_t LIMITLO2EN:1;                 /* 19 Reserved */
    volatile uint32_t PPB1_REQSTAMP:12;             /* 31:20 ADC Post Processing Block 1 Request Time Stamp */
};

union ADCPPB3TRIPLO_REG {
    volatile uint32_t  all;
    struct  ADCPPB3TRIPLO_BITS  bit;
};

struct ADCPPB4CONFIG_BITS {              /* bits description */
    volatile uint32_t PPB4_CONFIG:5;                     /* 4:0 ADC Post Processing Block 4 Configuration */
    volatile uint32_t PPB4_TWOSCOMPEN:1;                 /* 5 ADC Post Processing Block 4 Two's Complement Enable */
    volatile uint32_t PPB4_CBCEN:1;                      /* 6 Cycle By Cycle Enable */
    volatile uint32_t PPB4_ABSEN:1;                      /* 7  */
    volatile uint32_t rsvd1:24;                          /* 31:8 Reserved */
};

union ADCPPB4CONFIG_REG {
    volatile uint32_t  all;
    struct  ADCPPB4CONFIG_BITS  bit;
};

struct ADCPPB4STAMP_BITS {               /* bits description */
    volatile uint32_t PPB4_DLYSTAMP:12;                  /* 11:0 ADC Post Processing Block 4 Delay Time Stamp */
    volatile uint32_t rsvd1:20;                          /* 31:12 Reserved */
};

union ADCPPB4STAMP_REG {
    volatile uint32_t  all;
    struct  ADCPPB4STAMP_BITS  bit;
};

struct ADCPPB4OFFCAL_BITS {              /* bits description */
    volatile uint32_t PPB4_OFFCAL:10;                    /* 9:0 ADC Post Processing Block 4 Offset Correction */
    volatile uint32_t rsvd1:22;                          /* 31:10 Reserved */
};

union ADCPPB4OFFCAL_REG {
    volatile uint32_t  all;
    struct  ADCPPB4OFFCAL_BITS  bit;
};

struct ADCPPB4OFFREF_BITS {              /* bits description */
    volatile uint32_t PPB4_OFFREF:12;                    /* 11:0 ADC PPB4 Offset Calibration */
    volatile uint32_t rsvd1:20;                          /* 31:12 Reserved */
};

union ADCPPB4OFFREF_REG {
    volatile uint32_t  all;
    struct  ADCPPB4OFFREF_BITS  bit;
};

struct ADCPPB4TRIPHI_BITS {              /* bits description */
    volatile uint32_t LIMITHI:24;                   /* 23:0 ADC Post Processing Block 3 Trip High Limit */
    volatile uint32_t rsvd1:8;                      /* 31:24 Reserved */
};

union ADCPPB4TRIPHI_REG {
    volatile uint32_t  all;
    struct  ADCPPB4TRIPHI_BITS  bit;
};

struct ADCPPB4TRIPLO_BITS {              /* bits description */
    volatile uint32_t LIMITLO:12;                   /* 11:0 ADC Post Processing Block 1 Trip Low Limit */
    volatile uint32_t LSIGN:1;                      /* 12 Low Limit Sign Bit */
    volatile uint32_t rsvd1:6;                      /* 18:13 Reserved */
    volatile uint32_t LIMITLO2EN:1;                 /* 19 Reserved */
    volatile uint32_t PPB1_REQSTAMP:12;             /* 31:20 ADC Post Processing Block 1 Request Time Stamp */
};

union ADCPPB4TRIPLO_REG {
    volatile uint32_t  all;
    struct  ADCPPB4TRIPLO_BITS  bit;
};


struct ADCSAFECHECKRESEN1_BITS {         /* bits description */
    volatile uint32_t SOC0CHKEN:2;                 /* 1:0 ADC SOC0 Safety Checker Result Enable */
    volatile uint32_t SOC1CHKEN:2;                 /* 3:2 ADC SOC1 Safety Checker Result Enable */
    volatile uint32_t SOC2CHKEN:2;                 /* 5:4 ADC SOC2 Safety Checker Result Enable */
    volatile uint32_t SOC3CHKEN:2;                 /* 7:6 ADC SOC3 Safety Checker Result Enable */
    volatile uint32_t SOC4CHKEN:2;                 /* 9:8 ADC SOC4 Safety Checker Result Enable */
    volatile uint32_t SOC5CHKEN:2;                 /* 11:10 ADC SOC5 Safety Checker Result Enable */
    volatile uint32_t SOC6CHKEN:2;                 /* 13:12 ADC SOC6 Safety Checker Result Enable */
    volatile uint32_t SOC7CHKEN:2;                 /* 15:14 ADC SOC7 Safety Checker Result Enable */
    volatile uint32_t SOC8CHKEN:2;                 /* 17:16 ADC SOC8 Safety Checker Result Enable */
    volatile uint32_t SOC9CHKEN:2;                 /* 19:18 ADC SOC9 Safety Checker Result Enable */
    volatile uint32_t SOC10CHKEN:2;                /* 21:20 ADC SOC10 Safety Checker Result Enable */
    volatile uint32_t SOC11CHKEN:2;                /* 23:22 ADC SOC11 Safety Checker Result Enable */
    volatile uint32_t SOC12CHKEN:2;                /* 25:24 ADC SOC12 Safety Checker Result Enable */
    volatile uint32_t SOC13CHKEN:2;                /* 27:26 ADC SOC13 Safety Checker Result Enable */
    volatile uint32_t SOC14CHKEN:2;                /* 29:28 ADC SOC14 Safety Checker Result Enable */
    volatile uint32_t SOC15CHKEN:2;                /* 31:30 ADC SOC15 Safety Checker Result Enable */
};

union ADCSAFECHECKRESEN1_REG {
    volatile uint32_t  all;
    struct  ADCSAFECHECKRESEN1_BITS  bit;
};

struct ADCSAFECHECKRESEN2_BITS {         /* bits description */
    volatile uint32_t SOC16CHKEN:2;                 /* 1:0 ADC SOC16 Safety Checker Result Enable */
    volatile uint32_t SOC17CHKEN:2;                 /* 3:2 ADC SOC17 Safety Checker Result Enable */
    volatile uint32_t SOC18CHKEN:2;                 /* 5:4 ADC SOC18 Safety Checker Result Enable */
    volatile uint32_t SOC19CHKEN:2;                 /* 7:6 ADC SOC19 Safety Checker Result Enable */
    volatile uint32_t SOC20CHKEN:2;                 /* 9:8 ADC SOC20 Safety Checker Result Enable */
    volatile uint32_t SOC21CHKEN:2;                 /* 11:10 ADC SOC21 Safety Checker Result Enable */
    volatile uint32_t SOC22CHKEN:2;                 /* 13:12 ADC SOC22 Safety Checker Result Enable */
    volatile uint32_t SOC23CHKEN:2;                 /* 15:14 ADC SOC23 Safety Checker Result Enable */
    volatile uint32_t SOC24CHKEN:2;                 /* 17:16 ADC SOC24 Safety Checker Result Enable */
    volatile uint32_t SOC25CHKEN:2;                 /* 19:18 ADC SOC25 Safety Checker Result Enable */
    volatile uint32_t SOC26CHKEN:2;                 /* 21:20 ADC SOC26 Safety Checker Result Enable */
    volatile uint32_t SOC27CHKEN:2;                 /* 23:22 ADC SOC27 Safety Checker Result Enable */
    volatile uint32_t SOC28CHKEN:2;                 /* 25:24 ADC SOC28 Safety Checker Result Enable */
    volatile uint32_t SOC29CHKEN:2;                 /* 27:26 ADC SOC29 Safety Checker Result Enable */
    volatile uint32_t SOC30CHKEN:2;                 /* 29:28 ADC SOC30 Safety Checker Result Enable */
    volatile uint32_t SOC31CHKEN:2;                 /* 31:30 ADC SOC31 Safety Checker Result Enable */
};

union ADCSAFECHECKRESEN2_REG {
    volatile uint32_t  all;
    struct  ADCSAFECHECKRESEN2_BITS  bit;
};

struct ADCINTCYCLE_BITS {              /* bits description */
    volatile uint32_t ADC_INT_CYCLE_DELAY:16;      /* 15:0 Delay time of ADC early interrupt */
    volatile uint32_t rsvd1:16;                    /* 31:16 Reserved */
};

union ADCINTCYCLE_REG {
    volatile uint32_t  all;
    struct  ADCINTCYCLE_BITS  bit;
};

struct REP1CTL_BITS {                   /* bits description */
    volatile uint32_t MODE:1;                      /* 0 ADC Trigger Repeater 1 Mode Select */
    volatile uint32_t ACTIVEMODE:1;                /* 1 ADC Trigger Repeater 1 Active Mode */
    volatile uint32_t rsvd1:1;                     /* 2 Reserved */
    volatile uint32_t MODULEBUSY:1;                /* 3 ADC Trigger Repeater 1 Module Busy */
    volatile uint32_t rsvd2:1;                     /* 4 Reserved */
    volatile uint32_t rsvd3:1;                     /* 5 Reserved */
    volatile uint32_t PHASEOVF:1;                  /* 6 ADC Trigger Repeater 1 Phase Delay Overflow */
    volatile uint32_t TRIGGEROVF:1;                /* 7 ADC Trigger Repeater 1 Oversampled Trigger Overflow */
    volatile uint32_t TRIGGER:7;                   /* 14:8 ADC Trigger Repeater 1 Trigger Select */
    volatile uint32_t rsvd4:1;                     /* 15 Reserved */
    volatile uint32_t SYNCINSEL:5;                 /* 20:16 ADC Trigger Repeater 1 Sync. In Select */
    volatile uint32_t rsvd5:2;                     /* 22:21 Reserved */
    volatile uint32_t SWSYNC:1;                    /* 23 ADC Trigger Repeater 1 Software Sync. */
    volatile uint32_t rsvd6:8;                     /* 31:24 Reserved */
};

union REP1CTL_REG {
    volatile uint32_t  all;
    struct  REP1CTL_BITS  bit;
};

struct REP1N_BITS {                     /* bits description */
    volatile uint32_t NSEL:7;                      /* 6:0 ADC Trigger Repeater 1 Trigger Number Selection */
    volatile uint32_t rsvd1:9;                     /* 15:7 Reserved */
    volatile uint32_t NCOUNT:7;                    /* 22:16 ADC Trigger Repeater 1 Trigger Counter */
    volatile uint32_t rsvd2:9;                     /* 31:23 Reserved */
};

union REP1N_REG {
    volatile uint32_t  all;
    struct  REP1N_BITS  bit;
};

struct REP1PHASE_BITS {                 /* bits description */
    volatile uint32_t PHASE:16;                    /* 15:0 ADC Trigger Repeater 1 Phase Delay Configuration */
    volatile uint32_t PHASECOUNT:16;               /* 31:16 ADC Trigger Repeater 1 Phase Delay Status */
};

union REP1PHASE_REG {
    volatile uint32_t  all;
    struct  REP1PHASE_BITS  bit;
};

struct REP1SPREAD_BITS {                /* bits description */
    volatile uint32_t SPREAD:16;                   /* 15:0 ADC Trigger Repeater 1 Spread Delay Configuration */
    volatile uint32_t SPREADCOUNT:16;              /* 31:16 ADC Trigger Repeater 1 Spread Delay Status */
};

union REP1SPREAD_REG {
    volatile uint32_t  all;
    struct  REP1SPREAD_BITS  bit;
};

struct REP1FRC_BITS {                   /* bits description */
    volatile uint32_t SWFRC:1;                     /* 0 ADC Trigger Repeater 1 Software Force */
    volatile uint32_t rsvd1:31;                    /* 31:1 Reserved */
};

union REP1FRC_REG {
    volatile uint32_t  all;
    struct  REP1FRC_BITS  bit;
};

struct REP2CTL_BITS {                   /* bits description */
    volatile uint32_t MODE:1;                      /* 0 ADC Trigger Repeater 2 Mode Select */
    volatile uint32_t ACTIVEMODE:1;                /* 1 ADC Trigger Repeater 2 Active Mode */
    volatile uint32_t rsvd1:1;                     /* 2 Reserved */
    volatile uint32_t MODULEBUSY:1;                /* 3 ADC Trigger Repeater 2 Module Busy */
    volatile uint32_t rsvd2:1;                     /* 4 Reserved */
    volatile uint32_t rsvd3:1;                     /* 5 Reserved */
    volatile uint32_t PHASEOVF:1;                  /* 6 ADC Trigger Repeater 2 Phase Delay Overflow */
    volatile uint32_t TRIGGEROVF:1;                /* 7 ADC Trigger Repeater 2 Oversampled Trigger Overflow */
    volatile uint32_t TRIGGER:7;                   /* 14:8 ADC Trigger Repeater 2 Trigger Select */
    volatile uint32_t rsvd4:1;                     /* 15 Reserved */
    volatile uint32_t SYNCINSEL:5;                 /* 20:16 ADC Trigger Repeater 2 Sync. In Select */
    volatile uint32_t rsvd5:2;                     /* 22:21 Reserved */
    volatile uint32_t SWSYNC:1;                    /* 23 ADC Trigger Repeater 2 Software Sync. */
    volatile uint32_t rsvd6:8;                     /* 31:24 Reserved */
};

union REP2CTL_REG {
    volatile uint32_t  all;
    struct  REP2CTL_BITS  bit;
};

struct REP2N_BITS {                     /* bits description */
    volatile uint32_t NSEL:7;                      /* 6:0 ADC Trigger Repeater 2 Trigger Number Selection */
    volatile uint32_t rsvd1:9;                     /* 15:7 Reserved */
    volatile uint32_t NCOUNT:7;                    /* 22:16 ADC Trigger Repeater 2 Trigger Counter */
    volatile uint32_t rsvd2:9;                     /* 31:23 Reserved */
};

union REP2N_REG {
    volatile uint32_t  all;
    struct  REP2N_BITS  bit;
};

struct REP2PHASE_BITS {                 /* bits description */
    volatile uint32_t PHASE:16;                    /* 15:0 ADC Trigger Repeater 2 Phase Delay Configuration */
    volatile uint32_t PHASECOUNT:16;               /* 31:16 ADC Trigger Repeater 2 Phase Delay Status */
};

union REP2PHASE_REG {
    volatile uint32_t  all;
    struct  REP2PHASE_BITS  bit;
};

struct REP2SPREAD_BITS {                /* bits description */
    volatile uint32_t SPREAD:16;                   /* 15:0 ADC Trigger Repeater 2 Spread Delay Configuration */
    volatile uint32_t SPREADCOUNT:16;              /* 31:16 ADC Trigger Repeater 2 Spread Delay Status */
};

union REP2SPREAD_REG {
    volatile uint32_t  all;
    struct  REP2SPREAD_BITS  bit;
};

struct REP2FRC_BITS {                   /* bits description */
    volatile uint32_t SWFRC:1;                     /* 0 ADC Trigger Repeater 2 Software Force */
    volatile uint32_t rsvd1:31;                    /* 30:1 Reserved */
};

union REP2FRC_REG {
    volatile uint32_t  all;
    struct  REP2FRC_BITS  bit;
};

struct ADCPPB1LIMIT_BITS {              /* bits description */
    volatile uint32_t LIMIT:10;                    /* 9:0 Post Processing Block 1 Limit */
    volatile uint32_t rsvd1:22;                    /* 31:10 Reserved */
};

union ADCPPB1LIMIT_REG {
    volatile uint32_t  all;
    struct  ADCPPB1LIMIT_BITS  bit;
};

struct ADCPPBP1PCOUNT_BITS {            /* bits description */
    volatile uint32_t PCOUNT:10;                   /* 9:0 Post Processing Block 1 Partial Count */
    volatile uint32_t rsvd1:22;                     /* 31:10 Reserved */
};

union ADCPPBP1PCOUNT_REG {
    volatile uint32_t  all;
    struct  ADCPPBP1PCOUNT_BITS  bit;
};

struct ADCPPB1CONFIG2_BITS {            /* bits description */
    volatile uint32_t SHIFT:4;                     /* 3:0 Post Processing Block 1 Right Shift */
    volatile uint32_t SYNCINSEL:5;                 /* 8:4 Post Processing Block 1 Sync. Input Select */
    volatile uint32_t rsvd1:2;                     /* 10:9 Reserved */
    volatile uint32_t SWSYNC:1;                    /* 11 Post Processing Block 1 Software Force Sync. */
    volatile uint32_t OSINTSEL:1;                  /* 12 Post Processing Block 1 Interrupt Source Select */
    volatile uint32_t rsvd2:1;                     /* 13 Reserved */
    volatile uint32_t COMPSEL:2;                   /* 15:14 Post Processing Block 1 Compare Source Select */
    volatile uint32_t rsvd3:16;                    /* 31:16 Reserved */    
};

union ADCPPB1CONFIG2_REG {
    volatile uint32_t  all;
    struct  ADCPPB1CONFIG2_BITS  bit;
};

struct ADCPPB1PSUM_BITS {               /* bits description */
    volatile uint32_t PSUM:24;                     /* 23:0 Post Processing Block 1 Oversampling Partial Sum */
    volatile uint32_t SIGN:8;                      /* 31:24 Sign Extended Bits */
};

union ADCPPB1PSUM_REG {
    volatile uint32_t  all;
    struct  ADCPPB1PSUM_BITS  bit;
};

struct ADCPPB1PMAX_BITS {               /* bits description */
    volatile uint32_t PMAX:17;                     /* 16:0 Post Processing Block 1 Oversampling Partial Max */
    volatile uint32_t SIGN:15;                     /* 31:17 Sign Extended Bits */
};

union ADCPPB1PMAX_REG {
    volatile uint32_t  all;
    struct  ADCPPB1PMAX_BITS  bit;
};

struct ADCPPB1PMAXI_BITS {              /* bits description */
    volatile uint32_t PMAXI:10;                    /* 9:0 Post Processing Block 1 Oversampling Partial Index of Max */
    volatile uint32_t rsvd1:22;                     /* 31:10 Reserved */
};

union ADCPPB1PMAXI_REG {
    volatile uint32_t  all;
    struct  ADCPPB1PMAXI_BITS  bit;
};

struct ADCPPB1PMIN_BITS {               /* bits description */
    volatile uint32_t PMIN:17;                     /* 16:0 Post Processing Block 1 Oversampling Partial Min */
    volatile uint32_t SIGN:15;                     /* 31:17 Sign Extended Bits */
};

union ADCPPB1PMIN_REG {
    volatile uint32_t  all;
    struct  ADCPPB1PMIN_BITS  bit;
};

struct ADCPPB1PMINI_BITS {              /* bits description */
    volatile uint32_t PMINI:10;                    /* 9:0 Post Processing Block 1 Oversampling Partial Index of Min */
    volatile uint32_t rsvd1:22;                     /* 31:10 Reserved */
};

union ADCPPB1PMINI_REG {
    volatile uint32_t  all;
    struct  ADCPPB1PMINI_BITS  bit;
};

struct ADCPPB1TRIPLO2_BITS {            /* bits description */
    volatile uint32_t LIMITLO:24;                  /* 23:0 ADC Post Processing Block 1 Trip Low Limit */
    volatile uint32_t rsvd1:8;                     /* 31:24 Reserved */
};

union ADCPPB1TRIPLO2_REG {
    volatile uint32_t  all;
    struct  ADCPPB1TRIPLO2_BITS  bit;
};

struct ADCPPB2LIMIT_BITS {              /* bits description */
    volatile uint32_t LIMIT:10;                    /* 9:0 Post Processing Block 2 Limit */
    volatile uint32_t rsvd1:22;                     /* 31:10 Reserved */
};

union ADCPPB2LIMIT_REG {
    volatile uint32_t  all;
    struct  ADCPPB2LIMIT_BITS  bit;
};

struct ADCPPBP2PCOUNT_BITS {            /* bits description */
    volatile uint32_t PCOUNT:10;                   /* 9:0 Post Processing Block 2 Partial Count */
    volatile uint32_t rsvd1:22;                     /* 31:10 Reserved */
};

union ADCPPBP2PCOUNT_REG {
    volatile uint32_t  all;
    struct  ADCPPBP2PCOUNT_BITS  bit;
};

struct ADCPPB2CONFIG2_BITS {            /* bits description */
    volatile uint32_t SHIFT:4;                     /* 3:0 Post Processing Block 2 Right Shift */
    volatile uint32_t SYNCINSEL:5;                 /* 8:4 Post Processing Block 2 Sync. Input Select */
    volatile uint32_t rsvd1:2;                     /* 10:9 Reserved */
    volatile uint32_t SWSYNC:1;                    /* 11 Post Processing Block 2 Software Force Sync. */
    volatile uint32_t OSINTSEL:1;                  /* 12 Post Processing Block 2 Interrupt Source Select */
    volatile uint32_t rsvd2:1;                     /* 13 Reserved */
    volatile uint32_t COMPSEL:2;                   /* 15:14 Post Processing Block 2 Compare Source Select */
    volatile uint32_t rsvd3:16;                    /* 31:16 Reserved */
};

union ADCPPB2CONFIG2_REG {
    volatile uint32_t  all;
    struct  ADCPPB2CONFIG2_BITS  bit;
};

struct ADCPPB2PSUM_BITS {               /* bits description */
    volatile uint32_t PSUM:24;                     /* 23:0 Post Processing Block 2 Oversampling Partial Sum */
    volatile uint32_t SIGN:8;                      /* 31:24 Sign Extended Bits */
};

union ADCPPB2PSUM_REG {
    volatile uint32_t  all;
    struct  ADCPPB2PSUM_BITS  bit;
};

struct ADCPPB2PMAX_BITS {               /* bits description */
    volatile uint32_t PMAX:17;                     /* 16:0 Post Processing Block 2 Oversampling Partial Max */
    volatile uint32_t SIGN:15;                     /* 31:17 Sign Extended Bits */
};

union ADCPPB2PMAX_REG {
    volatile uint32_t  all;
    struct  ADCPPB2PMAX_BITS  bit;
};

struct ADCPPB2PMAXI_BITS {              /* bits description */
    volatile uint32_t PMAXI:10;                    /* 9:0 Post Processing Block 2 Oversampling Partial Index of Max */
    volatile uint32_t rsvd1:22;                     /* 31:10 Reserved */
};

union ADCPPB2PMAXI_REG {
    volatile uint32_t  all;
    struct  ADCPPB2PMAXI_BITS  bit;
};

struct ADCPPB2PMIN_BITS {               /* bits description */
    volatile uint32_t PMIN:17;                     /* 16:0 Post Processing Block 2 Oversampling Partial Min */
    volatile uint32_t SIGN:15;                     /* 31:17 Sign Extended Bits */
};

union ADCPPB2PMIN_REG {
    volatile uint32_t  all;
    struct  ADCPPB2PMIN_BITS  bit;
};

struct ADCPPB2PMINI_BITS {              /* bits description */
    volatile uint32_t PMINI:10;                    /* 9:0 Post Processing Block 2 Oversampling Partial Index of Min */
    volatile uint32_t rsvd1:22;                     /* 31:10 Reserved */
};

union ADCPPB2PMINI_REG {
    volatile uint32_t  all;
    struct  ADCPPB2PMINI_BITS  bit;
};

struct ADCPPB2TRIPLO2_BITS {            /* bits description */
    volatile uint32_t LIMITLO:24;                  /* 23:0 ADC Post Processing Block 2 Trip Low Limit */
    volatile uint32_t rsvd1:8;                     /* 31:24 Reserved */
};

union ADCPPB2TRIPLO2_REG {
    volatile uint32_t  all;
    struct  ADCPPB2TRIPLO2_BITS  bit;
};

struct ADCPPB3LIMIT_BITS {              /* bits description */
    volatile uint32_t LIMIT:10;                    /* 9:0 Post Processing Block 3 Limit */
    volatile uint32_t rsvd1:22;                     /* 31:10 Reserved */
};

union ADCPPB3LIMIT_REG {
    volatile uint32_t  all;
    struct  ADCPPB3LIMIT_BITS  bit;
};

struct ADCPPBP3PCOUNT_BITS {            /* bits description */
    volatile uint32_t PCOUNT:10;                   /* 9:0 Post Processing Block 3 Partial Count */
    volatile uint32_t rsvd1:22;                     /* 31:10 Reserved */
};

union ADCPPBP3PCOUNT_REG {
    volatile uint32_t  all;
    struct  ADCPPBP3PCOUNT_BITS  bit;
};

struct ADCPPB3CONFIG2_BITS {            /* bits description */
    volatile uint32_t SHIFT:4;                     /* 3:0 Post Processing Block 3 Right Shift */
    volatile uint32_t SYNCINSEL:5;                 /* 8:4 Post Processing Block 3 Sync. Input Select */
    volatile uint32_t rsvd1:2;                     /* 10:9 Reserved */
    volatile uint32_t SWSYNC:1;                    /* 11 Post Processing Block 3 Software Force Sync. */
    volatile uint32_t OSINTSEL:1;                  /* 12 Post Processing Block 3 Interrupt Source Select */
    volatile uint32_t rsvd2:1;                     /* 13 Reserved */
    volatile uint32_t COMPSEL:2;                   /* 15:14 Post Processing Block 3 Compare Source Select */
    volatile uint32_t rsvd3:16;                    /* 31:16 Reserved */
};

union ADCPPB3CONFIG2_REG {
    volatile uint32_t  all;
    struct  ADCPPB3CONFIG2_BITS  bit;
};

struct ADCPPB3PSUM_BITS {               /* bits description */
    volatile uint32_t PSUM:24;                     /* 23:0 Post Processing Block 3 Oversampling Partial Sum */
    volatile uint32_t SIGN:8;                      /* 31:24 Sign Extended Bits */
};

union ADCPPB3PSUM_REG {
    volatile uint32_t  all;
    struct  ADCPPB3PSUM_BITS  bit;
};

struct ADCPPB3PMAX_BITS {               /* bits description */
    volatile uint32_t PMAX:17;                     /* 16:0 Post Processing Block 3 Oversampling Partial Max */
    volatile uint32_t SIGN:15;                     /* 31:17 Sign Extended Bits */
};

union ADCPPB3PMAX_REG {
    volatile uint32_t  all;
    struct  ADCPPB3PMAX_BITS  bit;
};

struct ADCPPB3PMAXI_BITS {              /* bits description */
    volatile uint32_t PMAXI:10;                    /* 9:0 Post Processing Block 3 Oversampling Partial Index of Max */
    volatile uint32_t rsvd1:22;                     /* 31:10 Reserved */
};

union ADCPPB3PMAXI_REG {
    volatile uint32_t  all;
    struct  ADCPPB3PMAXI_BITS  bit;
};

struct ADCPPB3PMIN_BITS {               /* bits description */
    volatile uint32_t PMIN:17;                     /* 16:0 Post Processing Block 3 Oversampling Partial Min */
    volatile uint32_t SIGN:15;                     /* 31:17 Sign Extended Bits */
};

union ADCPPB3PMIN_REG {
    volatile uint32_t  all;
    struct  ADCPPB3PMIN_BITS  bit;
};

struct ADCPPB3PMINI_BITS {              /* bits description */
    volatile uint32_t PMINI:10;                    /* 9:0 Post Processing Block 3 Oversampling Partial Index of Min */
    volatile uint32_t rsvd1:22;                     /* 31:10 Reserved */
};

union ADCPPB3PMINI_REG {
    volatile uint32_t  all;
    struct  ADCPPB3PMINI_BITS  bit;
};

struct ADCPPB3TRIPLO2_BITS {            /* bits description */
    volatile uint32_t LIMITLO:24;                  /* 23:0 ADC Post Processing Block 3 Trip Low Limit */
    volatile uint32_t rsvd1:8;                     /* 31:24 Reserved */
};

union ADCPPB3TRIPLO2_REG {
    volatile uint32_t  all;
    struct  ADCPPB3TRIPLO2_BITS  bit;
};

struct ADCPPB4LIMIT_BITS {              /* bits description */
    volatile uint32_t LIMIT:10;                    /* 9:0 Post Processing Block 4 Limit */
    volatile uint32_t rsvd1:22;                     /* 31:10 Reserved */
};

union ADCPPB4LIMIT_REG {
    volatile uint32_t  all;
    struct  ADCPPB4LIMIT_BITS  bit;
};

struct ADCPPBP4PCOUNT_BITS {            /* bits description */
    volatile uint32_t PCOUNT:10;                   /* 9:0 Post Processing Block 4 Partial Count */
    volatile uint32_t rsvd1:22;                     /* 31:10 Reserved */
};

union ADCPPBP4PCOUNT_REG {
    volatile uint32_t  all;
    struct  ADCPPBP4PCOUNT_BITS  bit;
};

struct ADCPPB4CONFIG2_BITS {            /* bits description */
    volatile uint32_t SHIFT:4;                     /* 3:0 Post Processing Block 4 Right Shift */
    volatile uint32_t SYNCINSEL:5;                 /* 8:4 Post Processing Block 4 Sync. Input Select */
    volatile uint32_t rsvd1:2;                     /* 10:9 Reserved */
    volatile uint32_t SWSYNC:1;                    /* 11 Post Processing Block 4 Software Force Sync. */
    volatile uint32_t OSINTSEL:1;                  /* 12 Post Processing Block 4 Interrupt Source Select */
    volatile uint32_t rsvd2:1;                     /* 13 Reserved */
    volatile uint32_t COMPSEL:2;                   /* 15:14 Post Processing Block 4 Compare Source Select */
    volatile uint32_t rsvd3:16;                    /* 31:16 Reserved */
};

union ADCPPB4CONFIG2_REG {
    volatile uint32_t  all;
    struct  ADCPPB4CONFIG2_BITS  bit;
};

struct ADCPPB4PSUM_BITS {               /* bits description */
    volatile uint32_t PSUM:24;                     /* 23:0 Post Processing Block 4 Oversampling Partial Sum */
    volatile uint32_t SIGN:8;                      /* 31:24 Sign Extended Bits */
};

union ADCPPB4PSUM_REG {
    volatile uint32_t  all;
    struct  ADCPPB4PSUM_BITS  bit;
};

struct ADCPPB4PMAX_BITS {               /* bits description */
    volatile uint32_t PMAX:17;                     /* 16:0 Post Processing Block 4 Oversampling Partial Max */
    volatile uint32_t SIGN:15;                     /* 31:17 Sign Extended Bits */
};

union ADCPPB4PMAX_REG {
    volatile uint32_t  all;
    struct  ADCPPB4PMAX_BITS  bit;
};

struct ADCPPB4PMAXI_BITS {              /* bits description */
    volatile uint32_t PMAXI:10;                    /* 9:0 Post Processing Block 4 Oversampling Partial Index of Max */
    volatile uint32_t rsvd1:22;                     /* 31:10 Reserved */
};

union ADCPPB4PMAXI_REG {
    volatile uint32_t  all;
    struct  ADCPPB4PMAXI_BITS  bit;
};

struct ADCPPB4PMIN_BITS {               /* bits description */
    volatile uint32_t PMIN:17;                     /* 16:0 Post Processing Block 4 Oversampling Partial Min */
    volatile uint32_t SIGN:15;                     /* 31:17 Sign Extended Bits */
};

union ADCPPB4PMIN_REG {
    volatile uint32_t  all;
    struct  ADCPPB4PMIN_BITS  bit;
};

struct ADCPPB4PMINI_BITS {              /* bits description */
    volatile uint32_t PMINI:10;                    /* 9:0 Post Processing Block 4 Oversampling Partial Index of Min */
    volatile uint32_t rsvd1:22;                     /* 31:10 Reserved */
};

union ADCPPB4PMINI_REG {
    volatile uint32_t  all;
    struct  ADCPPB4PMINI_BITS  bit;
};

struct ADCPPB4TRIPLO2_BITS {            /* bits description */
    volatile uint32_t LIMITLO:24;                  /* 23:0 ADC Post Processing Block 4 Trip Low Limit */
    volatile uint32_t rsvd1:8;                     /* 31:24 Reserved */
};

union ADCPPB4TRIPLO2_REG {
    volatile uint32_t  all;
    struct  ADCPPB4TRIPLO2_BITS  bit;
};

struct ADCDMA_BITS {              /* bits description */
    volatile uint32_t INT1_DMA_EN:1;                    /* 0 Enable of DMA request 1 */
    volatile uint32_t INT2_DMA_EN:1;                    /* 1 Enable of DMA request 2 */
    volatile uint32_t INT3_DMA_EN:1;                    /* 2 Enable of DMA request 3 */
    volatile uint32_t INT4_DMA_EN:1;                    /* 3 Enable of DMA request 4 */
    volatile uint32_t PPB1_HI_REQ_EN:1;                 /* 4 Enable of PPB1 Over-limit DMA request enabled */
    volatile uint32_t PPB1_LO_REQ_EN:1;                 /* 5 Enable of PPB1 Under-limit DMA request enabled */
    volatile uint32_t PPB1_ZERO_REQ_EN:1;               /* 6 Enable of PPB1 Over-Zero DMA request enabled */
    volatile uint32_t PPB2_HI_REQ_EN:1;                 /* 7 Enable of PPB2 Over-limit DMA request enabled */
    volatile uint32_t PPB2_LO_REQ_EN:1;                 /* 8 Enable of PPB2 Under-limit DMA request enabled */
    volatile uint32_t PPB2_ZERO_REQ_EN:1;               /* 9 Enable of PPB2 Over-Zero DMA request enabled */
    volatile uint32_t PPB3_HI_REQ_EN:1;                 /* 10 Enable of PPB3 Over-limit DMA request enabled */
    volatile uint32_t PPB3_LO_REQ_EN:1;                 /* 11 Enable of PPB3 Under-limit DMA request enabled */
    volatile uint32_t PPB3_ZERO_REQ_EN:1;               /* 12 Enable of PPB3 Over-Zero DMA request enabled */
    volatile uint32_t PPB4_HI_REQ_EN:1;                 /* 13 Enable of PPB4 Over-limit DMA request enabled */
    volatile uint32_t PPB4_LO_REQ_EN:1;                 /* 14 Enable of PPB4 Under-limit DMA request enabled */
    volatile uint32_t PPB4_ZERO_REQ_EN:1;               /* 15 Enable of PPB4 Over-Zero DMA request enabled */
    volatile uint32_t rsvd1:16;                         /* 31:16 Reserved */
};

union ADCDMA_REG {
    volatile uint32_t  all;
    struct  ADCDMA_BITS  bit;
};

struct ADCINTEN_BITS {              /* bits description */
    volatile uint32_t ADC_INT1EN:1;                 /* 0 ADC Interrupt 1 Output Enable */
    volatile uint32_t ADC_INT2EN:1;                 /* 1 ADC Interrupt 2 Output Enable */
    volatile uint32_t ADC_INT3EN:1;                 /* 2 ADC Interrupt 3 Output Enable */
    volatile uint32_t ADC_INT4EN:1;                 /* 3 ADC Interrupt 4 Output Enable */
    volatile uint32_t rsvd1:28;                     /* 31:4 Reserved */
};

union ADCINTEN_REG {
    volatile uint32_t  all;
    struct  ADCINTEN_BITS  bit;
};


struct ADCPPB1RESULT_BITS {              /* bits description */
    volatile uint32_t PPBRESULT:13;                 /* 12:0 ADC Post Processing Block Result */
    volatile uint32_t SIGN:19;                      /* 31:13  The sign bit of the result */
};

union ADCPPB1RESULT_REG {
    volatile uint32_t  all;
    struct  ADCPPB1RESULT_BITS  bit;
};

struct ADCPPB2RESULT_BITS {              /* bits description */
    volatile uint32_t PPBRESULT:13;                 /* 12:0 ADC Post Processing Block Result */
    volatile uint32_t SIGN:19;                      /* 31:13  The sign bit of the result */
};

union ADCPPB2RESULT_REG {
    volatile uint32_t  all;
    struct  ADCPPB2RESULT_BITS  bit;
};

struct ADCPPB3RESULT_BITS {              /* bits description */
    volatile uint32_t PPBRESULT:13;                 /* 12:0 ADC Post Processing Block Result */
    volatile uint32_t SIGN:19;                      /* 31:13  The sign bit of the result */
};

union ADCPPB3RESULT_REG {
    volatile uint32_t  all;
    struct  ADCPPB3RESULT_BITS  bit;
};

struct ADCPPB4RESULT_BITS {              /* bits description */
    volatile uint32_t PPBRESULT:13;                 /* 12:0 ADC Post Processing Block Result */
    volatile uint32_t SIGN:19;                      /* 31:13  The sign bit of the result */
};

union ADCPPB4RESULT_REG {
    volatile uint32_t  all;
    struct  ADCPPB4RESULT_BITS  bit;
};

struct ADCPPB1SUM_BITS {                /* bits description  */
    volatile uint32_t SUM:24;                      /* 23:0 Post Processing Block 1 Oversampling Sum  */
    volatile uint32_t SIGN:8;                      /* 31:24 Sign Extended Bits  */
};

union ADCPPB1SUM_REG {
    volatile uint32_t  all;
    struct  ADCPPB1SUM_BITS  bit;
};

struct ADCPPB1COUNT_BITS {              /* bits description  */
    volatile uint32_t COUNT:10;                    /* 9:0 Post Processing Block 1 Final Count  */
    volatile uint32_t rsvd1:22;                    /* 31:10 Reserved  */
};

union ADCPPB1COUNT_REG {
    volatile uint32_t  all;
    struct  ADCPPB1COUNT_BITS  bit;
};

struct ADCPPB2SUM_BITS {                /* bits description  */
    volatile uint32_t SUM:24;                      /* 23:0 Post Processing Block 2 Oversampling Sum  */
    volatile uint32_t SIGN:8;                      /* 31:24 Sign Extended Bits  */
};

union ADCPPB2SUM_REG {
    volatile uint32_t  all;
    struct  ADCPPB2SUM_BITS  bit;
};

struct ADCPPB2COUNT_BITS {              /* bits description  */
    volatile uint32_t COUNT:10;                    /* 9:0 Post Processing Block 2 Final Count  */
    volatile uint32_t rsvd1:22;                     /* 31:10 Reserved  */
};

union ADCPPB2COUNT_REG {
    volatile uint32_t  all;
    struct  ADCPPB2COUNT_BITS  bit;
};

struct ADCPPB3SUM_BITS {                /* bits description  */
    volatile uint32_t SUM:24;                      /* 23:0 Post Processing Block 3 Oversampling Sum  */
    volatile uint32_t SIGN:8;                      /* 31:24 Sign Extended Bits  */
};

union ADCPPB3SUM_REG {
    volatile uint32_t  all;
    struct  ADCPPB3SUM_BITS  bit;
};

struct ADCPPB3COUNT_BITS {              /* bits description  */
    volatile uint32_t COUNT:10;                    /* 9:0 Post Processing Block 3 Final Count  */
    volatile uint32_t rsvd1:22;                     /* 31:10 Reserved  */
};

union ADCPPB3COUNT_REG {
    volatile uint32_t  all;
    struct  ADCPPB3COUNT_BITS  bit;
};

struct ADCPPB4SUM_BITS {                /* bits description  */
    volatile uint32_t SUM:24;                      /* 23:0 Post Processing Block 4 Oversampling Sum  */
    volatile uint32_t SIGN:8;                      /* 31:24 Sign Extended Bits  */
};

union ADCPPB4SUM_REG {
    volatile uint32_t  all;
    struct  ADCPPB4SUM_BITS  bit;
};

struct ADCPPB4COUNT_BITS {              /* bits description  */
    volatile uint32_t COUNT:10;                    /* 9:0 Post Processing Block 4 Final Count  */
    volatile uint32_t rsvd1:22;                     /* 31:10 Reserved  */
};

union ADCPPB4COUNT_REG {
    volatile uint32_t  all;
    struct  ADCPPB4COUNT_BITS  bit;
};

struct ADCPPB1MAX_BITS {                /* bits description  */
    volatile uint32_t MAX:13;                      /* 12:0 Post Processing Block 1 Oversampling Max */
    volatile uint32_t SIGN:19;                     /* 31:13 Sign Extended Bits  */
};

union ADCPPB1MAX_REG {
    volatile uint32_t  all;
    struct  ADCPPB1MAX_BITS  bit;
};

struct ADCPPB1MAXI_BITS {               /* bits description  */
    volatile uint32_t MAXI:10;                     /* 9:0 Post Processing Block 1 Oversampling Index of Max  */
    volatile uint32_t rsvd1:22;                    /* 31:10 Reserved  */
};

union ADCPPB1MAXI_REG {
    volatile uint32_t  all;
    struct  ADCPPB1MAXI_BITS  bit;
};

struct ADCPPB1MIN_BITS {                /* bits description  */
    volatile uint32_t MIN:13;                      /* 12:0 Post Processing Block 1 Oversampling Min */
    volatile uint32_t SIGN:19;                     /* 31:13 Sign Extended Bits  */
};

union ADCPPB1MIN_REG {
    volatile uint32_t  all;
    struct  ADCPPB1MIN_BITS  bit;
};

struct ADCPPB1MINI_BITS {               /* bits description  */
    volatile uint32_t MINI:10;                     /* 9:0 Post Processing Block 1 Oversampling Index of Min */
    volatile uint32_t rsvd1:22;                    /* 31:10 Reserved  */
};

union ADCPPB1MINI_REG {
    volatile uint32_t  all;
    struct  ADCPPB1MINI_BITS  bit;
};

struct ADCPPB2MAX_BITS {                /* bits description  */
    volatile uint32_t MAX:13;                      /* 12:0 Post Processing Block 2 Oversampling Max */
    volatile uint32_t SIGN:19;                     /* 31:13 Sign Extended Bits  */
};

union ADCPPB2MAX_REG {
    volatile uint32_t  all;
    struct  ADCPPB2MAX_BITS  bit;
};

struct ADCPPB2MAXI_BITS {               /* bits description  */
    volatile uint32_t MAXI:10;                     /* 9:0 Post Processing Block 2 Oversampling Index of Max  */
    volatile uint32_t rsvd1:22;                     /* 31:10 Reserved  */
};

union ADCPPB2MAXI_REG {
    volatile uint32_t  all;
    struct  ADCPPB2MAXI_BITS  bit;
};

struct ADCPPB2MIN_BITS {                /* bits description  */
    volatile uint32_t MIN:13;                      /* 12:0 Post Processing Block 2 Oversampling Min */
    volatile uint32_t SIGN:19;                     /* 31:13 Sign Extended Bits  */
};

union ADCPPB2MIN_REG {
    volatile uint32_t  all;
    struct  ADCPPB2MIN_BITS  bit;
};

struct ADCPPB2MINI_BITS {               /* bits description  */
    volatile uint32_t MINI:10;                     /* 9:0 Post Processing Block 2 Oversampling Index of Min */
    volatile uint32_t rsvd1:22;                     /* 31:10 Reserved  */
};

union ADCPPB2MINI_REG {
    volatile uint32_t  all;
    struct  ADCPPB2MINI_BITS  bit;
};

struct ADCPPB3MAX_BITS {                /* bits description  */
    volatile uint32_t MAX:13;                      /* 12:0 Post Processing Block 3 Oversampling Max */
    volatile uint32_t SIGN:19;                     /* 31:13 Sign Extended Bits  */
};

union ADCPPB3MAX_REG {
    volatile uint32_t  all;
    struct  ADCPPB3MAX_BITS  bit;
};

struct ADCPPB3MAXI_BITS {               /* bits description  */
    volatile uint32_t MAXI:10;                     /* 9:0 Post Processing Block 3 Oversampling Index of Max  */
    volatile uint32_t rsvd1:22;                     /* 31:10 Reserved  */
};

union ADCPPB3MAXI_REG {
    volatile uint32_t  all;
    struct  ADCPPB3MAXI_BITS  bit;
};

struct ADCPPB3MIN_BITS {                /* bits description  */
    volatile uint32_t MIN:13;                      /* 12:0 Post Processing Block 3 Oversampling Min */
    volatile uint32_t SIGN:19;                     /* 31:13 Sign Extended Bits  */
};

union ADCPPB3MIN_REG {
    volatile uint32_t  all;
    struct  ADCPPB3MIN_BITS  bit;
};

struct ADCPPB3MINI_BITS {               /* bits description  */
    volatile uint32_t MINI:10;                     /* 9:0 Post Processing Block 3 Oversampling Index of Min */
    volatile uint32_t rsvd1:22;                     /* 31:10 Reserved  */
};

union ADCPPB3MINI_REG {
    volatile uint32_t  all;
    struct  ADCPPB3MINI_BITS  bit;
};

struct ADCPPB4MAX_BITS {                /* bits description  */
    volatile uint32_t MAX:13;                      /* 12:0 Post Processing Block 4 Oversampling Max */
    volatile uint32_t SIGN:19;                     /* 31:13 Sign Extended Bits  */
};

union ADCPPB4MAX_REG {
    volatile uint32_t  all;
    struct  ADCPPB4MAX_BITS  bit;
};

struct ADCPPB4MAXI_BITS {               /* bits description  */
    volatile uint32_t MAXI:10;                     /* 9:0 Post Processing Block 4 Oversampling Index of Max  */
    volatile uint32_t rsvd1:22;                     /* 31:10 Reserved  */
};

union ADCPPB4MAXI_REG {
    volatile uint32_t  all;
    struct  ADCPPB4MAXI_BITS  bit;
};

struct ADCPPB4MIN_BITS {                /* bits description  */
    volatile uint32_t MIN:13;                      /* 12:0 Post Processing Block 4 Oversampling Min */
    volatile uint32_t SIGN:19;                     /* 31:13 Sign Extended Bits  */
};

union ADCPPB4MIN_REG {
    volatile uint32_t  all;
    struct  ADCPPB4MIN_BITS  bit;
};

struct ADCPPB4MINI_BITS {               /* bits description  */
    volatile uint32_t MINI:10;                     /* 9:0 Post Processing Block 4 Oversampling Index of Min */
    volatile uint32_t rsvd1:22;                     /* 31:10 Reserved  */
};

union ADCPPB4MINI_REG {
    volatile uint32_t  all;
    struct  ADCPPB4MINI_BITS  bit;
};

struct CHECKCONFIG_BITS {               /* bits description*/
    volatile uint32_t rsvd1:5;                     /*  4:0 Reserved */
    volatile uint32_t rsvd2:1;                     /*  5 Reserved*/
    volatile uint32_t SWSYNC:1;                    /*  6 Result Safe Check SW Force Sync.*/
    volatile uint32_t rsvd3:8;                     /*  14:7 Reserved*/
    volatile uint32_t CHKEN:1;                     /*  15 Result Safe Check Module Enable*/
    volatile uint32_t rsvd4:16;                    /*  31:16 Reserved*/
};

union CHECKCONFIG_REG {
    volatile uint32_t  all;
    struct  CHECKCONFIG_BITS  bit;
};

struct CHECKSTATUS_BITS {               /* bits description*/
    volatile uint32_t RES1READY:1;                 /*  0 Result Safe Check Result 1  Arrived */
    volatile uint32_t RES2READY:1;                 /*  1 Result Safe Check Result 2  Arrived */
    volatile uint32_t OOT:1;                       /*  2 Safe Check OOT Flag */
    volatile uint32_t rsvd1:29;                    /*  31:3 Reserved */
};

union CHECKSTATUS_REG {
    volatile uint32_t  all;
    struct  CHECKSTATUS_BITS  bit;
};

struct ADCRESSEL1_BITS {                /* bits description*/
    volatile uint32_t ADCSEL:3;                    /*  2:0 Result Safe Check ADC Select 1 */
    volatile uint32_t rsvd1:1;                     /*  3 Reserved */
    volatile uint32_t ADCRESULTSEL:6;              /*  9:4 Result Safe Check Result Select 1 */
    volatile uint32_t rsvd2:22;                     /*  31:10 Reserved */
};

union ADCRESSEL1_REG {
    volatile uint32_t  all;
    struct  ADCRESSEL1_BITS  bit;
};

struct ADCRESSEL2_BITS {                /* bits description*/
    volatile uint32_t ADCSEL:3;                    /*  2:0 Result Safe Check ADC Select 2 */
    volatile uint32_t rsvd1:1;                     /*  3 Reserved */
    volatile uint32_t ADCRESULTSEL:6;              /*  9:4 Result Safe Check Result Select 2 */
    volatile uint32_t rsvd2:22;                     /*  31:10 Reserved */
};

union ADCRESSEL2_REG {
    volatile uint32_t  all;
    struct  ADCRESSEL2_BITS  bit;
};

struct TOLERANCE_BITS {                 /* bits description*/
    volatile uint32_t TOLERANCE:24;                /*  23:0 Result Safe Check Tolerance */
    volatile uint32_t rsvd1:8;                     /*  31:24 Reserved */
};

union TOLERANCE_REG {
    volatile uint32_t  all;
    struct  TOLERANCE_BITS  bit;
};

struct CHECKRESULT1_BITS {              /* bits description*/
    volatile uint32_t RESULT:24;                   /*  23:0 Result Safe Check Captured Result */
    volatile uint32_t rsvd1:8;                     /*  31:24 Reserved */
};

union CHECKRESULT1_REG {
    volatile uint32_t  all;
    struct  CHECKRESULT1_BITS  bit;
};

struct CHECKRESULT2_BITS {              /* bits description*/
    volatile uint32_t RESULT:24;                   /*  23:0 Result Safe Check Captured Result */
    volatile uint32_t rsvd1:8;                     /*  31:24 Reserved */
};

union CHECKRESULT2_REG {
    volatile uint32_t  all;
    struct  CHECKRESULT2_BITS  bit;
};

struct OOTFLG_BITS {                    /* bits description*/
    volatile uint32_t OOT1:1;                      /*  0 Checker 1 Out-of-Tolerance Flag*/
    volatile uint32_t OOT2:1;                      /*  1 Checker 2 Out-of-Tolerance Flag*/
    volatile uint32_t OOT3:1;                      /*  2 Checker 3 Out-of-Tolerance Flag*/
    volatile uint32_t OOT4:1;                      /*  3 Checker 4 Out-of-Tolerance Flag*/
    volatile uint32_t OOT5:1;                      /*  4 Checker 5 Out-of-Tolerance Flag*/
    volatile uint32_t OOT6:1;                      /*  5 Checker 6 Out-of-Tolerance Flag*/
    volatile uint32_t OOT7:1;                      /*  6 Checker 7 Out-of-Tolerance Flag*/
    volatile uint32_t OOT8:1;                      /*  7 Checker 8 Out-of-Tolerance Flag*/
    volatile uint32_t rsvd1:24;                    /*  31:8 Reserved */
};

union OOTFLG_REG {
    volatile uint32_t  all;
    struct  OOTFLG_BITS  bit;
};

struct OOTFLGCLR_BITS {                 /* bits description*/
    volatile uint32_t OOT1:1;                      /*  0 Checker 1 OOT Flag Clear */
    volatile uint32_t OOT2:1;                      /*  1 Checker 2 OOT Flag Clear */
    volatile uint32_t OOT3:1;                      /*  2 Checker 3 OOT Flag Clear */
    volatile uint32_t OOT4:1;                      /*  3 Checker 4 OOT Flag Clear */
    volatile uint32_t OOT5:1;                      /*  4 Checker 5 OOT Flag Clear */
    volatile uint32_t OOT6:1;                      /*  5 Checker 6 OOT Flag Clear */
    volatile uint32_t OOT7:1;                      /*  6 Checker 7 OOT Flag Clear */
    volatile uint32_t OOT8:1;                      /*  7 Checker 8 OOT Flag Clear */
    volatile uint32_t rsvd1:24;                    /*  31:8 Reserved */
};

union OOTFLGCLR_REG {
    volatile uint32_t  all;
    struct  OOTFLGCLR_BITS  bit;
};

struct RES1OVF_BITS {                   /* bits description*/
    volatile uint32_t RES1OVF1:1;                  /*  0 Checker 1 Result 1  Overflow Flag */
    volatile uint32_t RES1OVF2:1;                  /*  1 Checker 2 Result 1  Overflow Flag */
    volatile uint32_t RES1OVF3:1;                  /*  2 Checker 3 Result 1  Overflow Flag */
    volatile uint32_t RES1OVF4:1;                  /*  3 Checker 4 Result 1  Overflow Flag */
    volatile uint32_t RES1OVF5:1;                  /*  4 Checker 5 Result 1 Overflow Flag */
    volatile uint32_t RES1OVF6:1;                  /*  5 Checker 6 Result 1  Overflow Flag */
    volatile uint32_t RES1OVF7:1;                  /*  6 Checker 7 Result 1  Overflow Flag */
    volatile uint32_t RES1OVF8:1;                  /*  7 Checker 8 Result 1  Overflow Flag */
    volatile uint32_t rsvd1:24;                    /*  31:8 Reserved */
};

union RES1OVF_REG {
    volatile uint32_t  all;
    struct  RES1OVF_BITS  bit;
};

struct RES1OVFCLR_BITS {                /* bits description*/
    volatile uint32_t RES1OVF1:1;                  /*  0 Checker 1 Result 1   OVF Flag Clear */
    volatile uint32_t RES1OVF2:1;                  /*  1 Checker 2 Result 1   OVF Flag Clear */
    volatile uint32_t RES1OVF3:1;                  /*  2 Checker 3 Result 1   OVF Flag Clear */
    volatile uint32_t RES1OVF4:1;                  /*  3 Checker 4 Result 1   OVF Flag Clear */
    volatile uint32_t RES1OVF5:1;                  /*  4 Checker 5 Result 1   OVF Flag Clear */
    volatile uint32_t RES1OVF6:1;                  /*  5 Checker 6 Result 1   OVF Flag Clear */
    volatile uint32_t RES1OVF7:1;                  /*  6 Checker 7 Result 1   OVF Flag Clear */
    volatile uint32_t RES1OVF8:1;                  /*  7 Checker 8 Result 1   OVF Flag Clear */
    volatile uint32_t rsvd1:24;                    /*  31:8 Reserved */
};

union RES1OVFCLR_REG {
    volatile uint32_t  all;
    struct  RES1OVFCLR_BITS  bit;
};

struct RES2OVF_BITS {                   /* bits description*/
    volatile uint32_t RES2OVF1:1;                  /*  0 Checker 1 Result 2  Overflow Flag */
    volatile uint32_t RES2OVF2:1;                  /*  1 Checker 2 Result 2  Overflow Flag */
    volatile uint32_t RES2OVF3:1;                  /*  2 Checker 3 Result 2  Overflow Flag */
    volatile uint32_t RES2OVF4:1;                  /*  3 Checker 4 Result 2  Overflow Flag */
    volatile uint32_t RES2OVF5:1;                  /*  4 Checker 5 Result 2  Overflow Flag */
    volatile uint32_t RES2OVF6:1;                  /*  5 Checker 6 Result 2  Overflow Flag */
    volatile uint32_t RES2OVF7:1;                  /*  6 Checker 7 Result 2  Overflow Flag */
    volatile uint32_t RES2OVF8:1;                  /*  7 Checker 8 Result 2  Overflow Flag */
    volatile uint32_t rsvd1:24;                    /*  31:8 Reserved*/
};

union RES2OVF_REG {
    volatile uint32_t  all;
    struct  RES2OVF_BITS  bit;
};

struct RES2OVFCLR_BITS {                /* bits description*/
    volatile uint32_t RES2OVF1:1;                  /*  0 Checker 1 Result 2  OVF Flag Clear */
    volatile uint32_t RES2OVF2:1;                  /*  1 Checker 2 Result 2  OVF Flag Clear */
    volatile uint32_t RES2OVF3:1;                  /*  2 Checker 3 Result 2  OVF Flag Clear */
    volatile uint32_t RES2OVF4:1;                  /*  3 Checker 4 Result 2  OVF Flag Clear */
    volatile uint32_t RES2OVF5:1;                  /*  4 Checker 5 Result 2  OVF Flag Clear */
    volatile uint32_t RES2OVF6:1;                  /*  5 Checker 6 Result 2  OVF Flag Clear */
    volatile uint32_t RES2OVF7:1;                  /*  6 Checker 7 Result 2  OVF Flag Clear */
    volatile uint32_t RES2OVF8:1;                  /*  7 Checker 8 Result 2  OVF Flag Clear */
    volatile uint32_t rsvd1:24;                    /*  31:8 Reserved */
};

union RES2OVFCLR_REG {
    volatile uint32_t  all;
    struct  RES2OVFCLR_BITS  bit;
};

struct CHECKINTFLG_BITS {               /* bits description*/
    volatile uint32_t CHECKINT:1;                  /*  0 ADC Safety Checker Subsystem Interrupt Flag*/
    volatile uint32_t rsvd1:31;                    /*  31:1 Reserved */
};

union CHECKINTFLG_REG {
    volatile uint32_t  all;
    struct  CHECKINTFLG_BITS  bit;
};

struct CHECKINTFLGCLR_BITS {            /* bits description*/
    volatile uint32_t CHECKINTCLR:1;               /*  0 ADC Safety Checker Subsystem Interrupt Flag Clear*/
    volatile uint32_t rsvd1:31;                    /*  31:1 Reserved*/
};

union CHECKINTFLGCLR_REG {
    volatile uint32_t  all;
    struct  CHECKINTFLGCLR_BITS  bit;
};

struct CHECKINTSEL1_BITS {              /* bits description*/
    volatile uint32_t RES1OVF1EN:1;                /*  0 Overflow Enable from Checker 1 Result 1 */
    volatile uint32_t RES1OVF2EN:1;                /*  1 Overflow Enable from Checker 2 Result 1 */
    volatile uint32_t RES1OVF3EN:1;                /*  2 Overflow Enable from Checker 3 Result 1 */
    volatile uint32_t RES1OVF4EN:1;                /*  3 Overflow Enable from Checker 4 Result 1 */
    volatile uint32_t RES1OVF5EN:1;                /*  4 Overflow Enable from Checker 5 Result 1 */
    volatile uint32_t RES1OVF6EN:1;                /*  5 Overflow Enable from Checker 6 Result 1 */
    volatile uint32_t RES1OVF7EN:1;                /*  6 Overflow Enable from Checker 7 Result 1 */
    volatile uint32_t RES1OVF8EN:1;                /*  7 Overflow Enable from Checker 8 Result 1 */
    volatile uint32_t rsvd1:24;                    /*  31:8 Reserved */
};

union CHECKINTSEL1_REG {
    volatile uint32_t  all;
    struct  CHECKINTSEL1_BITS  bit;
};

struct CHECKINTSEL2_BITS {              /* bits description*/
    volatile uint32_t RES2OVF1EN:1;                /*  0 Overflow Enable from Checker 1 Result 2 */
    volatile uint32_t RES2OVF2EN:1;                /*  1 Overflow Enable from Checker 2 Result 2 */
    volatile uint32_t RES2OVF3EN:1;                /*  2 Overflow Enable from Checker 3 Result 2 */
    volatile uint32_t RES2OVF4EN:1;                /*  3 Overflow Enable from Checker 4 Result 2 */
    volatile uint32_t RES2OVF5EN:1;                /*  4 Overflow Enable from Checker 5 Result 2 */
    volatile uint32_t RES2OVF6EN:1;                /*  5 Overflow Enable from Checker 6 Result 2 */
    volatile uint32_t RES2OVF7EN:1;                /*  6 Overflow Enable from Checker 7 Result 2 */
    volatile uint32_t RES2OVF8EN:1;                /*  7 Overflow Enable from Checker 8 Result 2 */
    volatile uint32_t rsvd1:24;                    /*  31:8 Reserved */
};

union CHECKINTSEL2_REG {
    volatile uint32_t  all;
    struct  CHECKINTSEL2_BITS  bit;
};

struct CHECKINTSEL3_BITS {              /* bits description*/
    volatile uint32_t OOT1EN:1;                    /*  0 Out-of-Tolerance Enable from Checker 1 */
    volatile uint32_t OOT2EN:1;                    /*  1 Out-of-Tolerance Enable from Checker 2 */
    volatile uint32_t OOT3EN:1;                    /*  2 Out-of-Tolerance Enable from Checker 3 */
    volatile uint32_t OOT4EN:1;                    /*  3 Out-of-Tolerance Enable from Checker 4 */
    volatile uint32_t OOT5EN:1;                    /*  4 Out-of-Tolerance Enable from Checker 5 */
    volatile uint32_t OOT6EN:1;                    /*  5 Out-of-Tolerance Enable from Checker 6 */
    volatile uint32_t OOT7EN:1;                    /*  6 Out-of-Tolerance Enable from Checker 7 */
    volatile uint32_t OOT8EN:1;                    /*  7 Out-of-Tolerance Enable from Checker 8 */
    volatile uint32_t rsvd1:24;                    /*  31:8 Reserved */
};

union CHECKINTSEL3_REG {
    volatile uint32_t  all;
    struct  CHECKINTSEL3_BITS  bit;
};

struct CHECKEVT1SEL1_BITS {             /* bits description*/
    volatile uint32_t RES1OVF1EN:1;                /*  0 Overflow Enable from Checker 1 Result 1 */
    volatile uint32_t RES1OVF2EN:1;                /*  1 Overflow Enable from Checker 2 Result 1 */
    volatile uint32_t RES1OVF3EN:1;                /*  2 Overflow Enable from Checker 3 Result 1 */
    volatile uint32_t RES1OVF4EN:1;                /*  3 Overflow Enable from Checker 4 Result 1 */
    volatile uint32_t RES1OVF5EN:1;                /*  4 Overflow Enable from Checker 5 Result 1 */
    volatile uint32_t RES1OVF6EN:1;                /*  5 Overflow Enable from Checker 6 Result 1 */
    volatile uint32_t RES1OVF7EN:1;                /*  6 Overflow Enable from Checker 7 Result 1 */
    volatile uint32_t RES1OVF8EN:1;                /*  7 Overflow Enable from Checker 8 Result 1 */
    volatile uint32_t rsvd1:24;                    /*  31:8 Reserved */
};

union CHECKEVT1SEL1_REG {
    volatile uint32_t  all;
    struct  CHECKEVT1SEL1_BITS  bit;
};

struct CHECKEVT1SEL2_BITS {             /* bits description*/
    volatile uint32_t RES2OVF1EN:1;                /*  0 Overflow Enable from Checker 1 Result 2 */
    volatile uint32_t RES2OVF2EN:1;                /*  1 Overflow Enable from Checker 2 Result 2 */
    volatile uint32_t RES2OVF3EN:1;                /*  2 Overflow Enable from Checker 3 Result 2 */
    volatile uint32_t RES2OVF4EN:1;                /*  3 Overflow Enable from Checker 4 Result 2 */
    volatile uint32_t RES2OVF5EN:1;                /*  4 Overflow Enable from Checker 5 Result 2 */
    volatile uint32_t RES2OVF6EN:1;                /*  5 Overflow Enable from Checker 6 Result 2 */
    volatile uint32_t RES2OVF7EN:1;                /*  6 Overflow Enable from Checker 7 Result 2 */
    volatile uint32_t RES2OVF8EN:1;                /*  7 Overflow Enable from Checker 8 Result 2 */
    volatile uint32_t rsvd1:24;                    /*  31:8 Reserved */
};

union CHECKEVT1SEL2_REG {
    volatile uint32_t  all;
    struct  CHECKEVT1SEL2_BITS  bit;
};

struct CHECKEVT1SEL3_BITS {             /* bits description*/
    volatile uint32_t OOT1EN:1;                    /*  0 Out-of-Tolerance Enable from Checker 1 */
    volatile uint32_t OOT2EN:1;                    /*  1 Out-of-Tolerance Enable from Checker 2 */
    volatile uint32_t OOT3EN:1;                    /*  2 Out-of-Tolerance Enable from Checker 3 */
    volatile uint32_t OOT4EN:1;                    /*  3 Out-of-Tolerance Enable from Checker 4 */
    volatile uint32_t OOT5EN:1;                    /*  4 Out-of-Tolerance Enable from Checker 5 */
    volatile uint32_t OOT6EN:1;                    /*  5 Out-of-Tolerance Enable from Checker 6 */
    volatile uint32_t OOT7EN:1;                    /*  6 Out-of-Tolerance Enable from Checker 7 */
    volatile uint32_t OOT8EN:1;                    /*  7 Out-of-Tolerance Enable from Checker 8 */
    volatile uint32_t rsvd1:24;                    /*  31:8 Reserved */
};

union CHECKEVT1SEL3_REG {
    volatile uint32_t  all;
    struct  CHECKEVT1SEL3_BITS  bit;
};

struct CHECKEVT2SEL1_BITS {             /* bits description*/
    volatile uint32_t RES1OVF1EN:1;                /*  0 Overflow Enable from Checker 1 Result 1 */
    volatile uint32_t RES1OVF2EN:1;                /*  1 Overflow Enable from Checker 2 Result 1 */
    volatile uint32_t RES1OVF3EN:1;                /*  2 Overflow Enable from Checker 3 Result 1 */
    volatile uint32_t RES1OVF4EN:1;                /*  3 Overflow Enable from Checker 4 Result 1 */
    volatile uint32_t RES1OVF5EN:1;                /*  4 Overflow Enable from Checker 5 Result 1 */
    volatile uint32_t RES1OVF6EN:1;                /*  5 Overflow Enable from Checker 6 Result 1 */
    volatile uint32_t RES1OVF7EN:1;                /*  6 Overflow Enable from Checker 7 Result 1 */
    volatile uint32_t RES1OVF8EN:1;                /*  7 Overflow Enable from Checker 8 Result 1 */
    volatile uint32_t rsvd1:24;                    /*  31:8 Reserved */
};

union CHECKEVT2SEL1_REG {
    volatile uint32_t  all;
    struct  CHECKEVT2SEL1_BITS  bit;
};

struct CHECKEVT2SEL2_BITS {             /* bits description*/
    volatile uint32_t RES2OVF1EN:1;                /*  0 Overflow Enable from Checker 1 Result 2 */
    volatile uint32_t RES2OVF2EN:1;                /*  1 Overflow Enable from Checker 2 Result 2 */
    volatile uint32_t RES2OVF3EN:1;                /*  2 Overflow Enable from Checker 3 Result 2 */
    volatile uint32_t RES2OVF4EN:1;                /*  3 Overflow Enable from Checker 4 Result 2 */
    volatile uint32_t RES2OVF5EN:1;                /*  4 Overflow Enable from Checker 5 Result 2 */
    volatile uint32_t RES2OVF6EN:1;                /*  5 Overflow Enable from Checker 6 Result 2 */
    volatile uint32_t RES2OVF7EN:1;                /*  6 Overflow Enable from Checker 7 Result 2 */
    volatile uint32_t RES2OVF8EN:1;                /*  7 Overflow Enable from Checker 8 Result 2 */
    volatile uint32_t rsvd1:24;                    /*  31:8 Reserved */
};

union CHECKEVT2SEL2_REG {
    volatile uint32_t  all;
    struct  CHECKEVT2SEL2_BITS  bit;
};

struct CHECKEVT2SEL3_BITS {             /* bits description*/
    volatile uint32_t OOT1EN:1;                    /*  0 Out-of-Tolerance Enable from Checker 1 */
    volatile uint32_t OOT2EN:1;                    /*  1 Out-of-Tolerance Enable from Checker 2 */
    volatile uint32_t OOT3EN:1;                    /*  2 Out-of-Tolerance Enable from Checker 3 */
    volatile uint32_t OOT4EN:1;                    /*  3 Out-of-Tolerance Enable from Checker 4 */
    volatile uint32_t OOT5EN:1;                    /*  4 Out-of-Tolerance Enable from Checker 5 */
    volatile uint32_t OOT6EN:1;                    /*  5 Out-of-Tolerance Enable from Checker 6 */
    volatile uint32_t OOT7EN:1;                    /*  6 Out-of-Tolerance Enable from Checker 7 */
    volatile uint32_t OOT8EN:1;                    /*  7 Out-of-Tolerance Enable from Checker 8 */
    volatile uint32_t rsvd1:24;                    /*  31:8 Reserved */
};

union CHECKEVT2SEL3_REG {
    volatile uint32_t  all;
    struct  CHECKEVT2SEL3_BITS  bit;
};

struct CHECKEVT3SEL1_BITS {             /* bits description*/
    volatile uint32_t RES1OVF1EN:1;                /*  0 Overflow Enable from Checker 1 Result 1 */
    volatile uint32_t RES1OVF2EN:1;                /*  1 Overflow Enable from Checker 2 Result 1 */
    volatile uint32_t RES1OVF3EN:1;                /*  2 Overflow Enable from Checker 3 Result 1 */
    volatile uint32_t RES1OVF4EN:1;                /*  3 Overflow Enable from Checker 4 Result 1 */
    volatile uint32_t RES1OVF5EN:1;                /*  4 Overflow Enable from Checker 5 Result 1 */
    volatile uint32_t RES1OVF6EN:1;                /*  5 Overflow Enable from Checker 6 Result 1 */
    volatile uint32_t RES1OVF7EN:1;                /*  6 Overflow Enable from Checker 7 Result 1 */
    volatile uint32_t RES1OVF8EN:1;                /*  7 Overflow Enable from Checker 8 Result 1 */
    volatile uint32_t rsvd1:24;                    /*  31:8 Reserved */
};

union CHECKEVT3SEL1_REG {
    volatile uint32_t  all;
    struct  CHECKEVT3SEL1_BITS  bit;
};

struct CHECKEVT3SEL2_BITS {             /* bits description*/
    volatile uint32_t RES2OVF1EN:1;                /*  0 Overflow Enable from Checker 1 Result 2 */
    volatile uint32_t RES2OVF2EN:1;                /*  1 Overflow Enable from Checker 2 Result 2 */
    volatile uint32_t RES2OVF3EN:1;                /*  2 Overflow Enable from Checker 3 Result 2 */
    volatile uint32_t RES2OVF4EN:1;                /*  3 Overflow Enable from Checker 4 Result 2 */
    volatile uint32_t RES2OVF5EN:1;                /*  4 Overflow Enable from Checker 5 Result 2 */
    volatile uint32_t RES2OVF6EN:1;                /*  5 Overflow Enable from Checker 6 Result 2 */
    volatile uint32_t RES2OVF7EN:1;                /*  6 Overflow Enable from Checker 7 Result 2 */
    volatile uint32_t RES2OVF8EN:1;                /*  7 Overflow Enable from Checker 8 Result 2 */
    volatile uint32_t rsvd1:24;                    /*  31:8 Reserved */
};

union CHECKEVT3SEL2_REG {
    volatile uint32_t  all;
    struct  CHECKEVT3SEL2_BITS  bit;
};

struct CHECKEVT3SEL3_BITS {             /* bits description*/
    volatile uint32_t OOT1EN:1;                    /*  0 Out-of-Tolerance Enable from Checker 1 */
    volatile uint32_t OOT2EN:1;                    /*  1 Out-of-Tolerance Enable from Checker 2 */
    volatile uint32_t OOT3EN:1;                    /*  2 Out-of-Tolerance Enable from Checker 3 */
    volatile uint32_t OOT4EN:1;                    /*  3 Out-of-Tolerance Enable from Checker 4 */
    volatile uint32_t OOT5EN:1;                    /*  4 Out-of-Tolerance Enable from Checker 5 */
    volatile uint32_t OOT6EN:1;                    /*  5 Out-of-Tolerance Enable from Checker 6 */
    volatile uint32_t OOT7EN:1;                    /*  6 Out-of-Tolerance Enable from Checker 7 */
    volatile uint32_t OOT8EN:1;                    /*  7 Out-of-Tolerance Enable from Checker 8 */
    volatile uint32_t rsvd1:24;                    /*  31:8 Reserved */
};

union CHECKEVT3SEL3_REG {
    volatile uint32_t  all;
    struct  CHECKEVT3SEL3_BITS  bit;
};

struct CHECKEVT4SEL1_BITS {             /* bits description*/
    volatile uint32_t RES1OVF1EN:1;                /*  0 Overflow Enable from Checker 1 Result 1 */
    volatile uint32_t RES1OVF2EN:1;                /*  1 Overflow Enable from Checker 2 Result 1 */
    volatile uint32_t RES1OVF3EN:1;                /*  2 Overflow Enable from Checker 3 Result 1 */
    volatile uint32_t RES1OVF4EN:1;                /*  3 Overflow Enable from Checker 4 Result 1 */
    volatile uint32_t RES1OVF5EN:1;                /*  4 Overflow Enable from Checker 5 Result 1 */
    volatile uint32_t RES1OVF6EN:1;                /*  5 Overflow Enable from Checker 6 Result 1 */
    volatile uint32_t RES1OVF7EN:1;                /*  6 Overflow Enable from Checker 7 Result 1 */
    volatile uint32_t RES1OVF8EN:1;                /*  7 Overflow Enable from Checker 8 Result 1 */
    volatile uint32_t rsvd1:24;                    /*  31:8 Reserved */
};

union CHECKEVT4SEL1_REG {
    volatile uint32_t  all;
    struct  CHECKEVT4SEL1_BITS  bit;
};

struct CHECKEVT4SEL2_BITS {             /* bits description*/
    volatile uint32_t RES2OVF1EN:1;                /*  0 Overflow Enable from Checker 1 Result 2 */
    volatile uint32_t RES2OVF2EN:1;                /*  1 Overflow Enable from Checker 2 Result 2 */
    volatile uint32_t RES2OVF3EN:1;                /*  2 Overflow Enable from Checker 3 Result 2 */
    volatile uint32_t RES2OVF4EN:1;                /*  3 Overflow Enable from Checker 4 Result 2 */
    volatile uint32_t RES2OVF5EN:1;                /*  4 Overflow Enable from Checker 5 Result 2 */
    volatile uint32_t RES2OVF6EN:1;                /*  5 Overflow Enable from Checker 6 Result 2 */
    volatile uint32_t RES2OVF7EN:1;                /*  6 Overflow Enable from Checker 7 Result 2 */
    volatile uint32_t RES2OVF8EN:1;                /*  7 Overflow Enable from Checker 8 Result 2 */
    volatile uint32_t rsvd1:24;                    /*  31:8 Reserved */
};

union CHECKEVT4SEL2_REG {
    volatile uint32_t  all;
    struct  CHECKEVT4SEL2_BITS  bit;
};

struct CHECKEVT4SEL3_BITS {             /* bits description*/
    volatile uint32_t OOT1EN:1;                    /*  0 Out-of-Tolerance Enable from Checker 1 */
    volatile uint32_t OOT2EN:1;                    /*  1 Out-of-Tolerance Enable from Checker 2 */
    volatile uint32_t OOT3EN:1;                    /*  2 Out-of-Tolerance Enable from Checker 3 */
    volatile uint32_t OOT4EN:1;                    /*  3 Out-of-Tolerance Enable from Checker 4 */
    volatile uint32_t OOT5EN:1;                    /*  4 Out-of-Tolerance Enable from Checker 5 */
    volatile uint32_t OOT6EN:1;                    /*  5 Out-of-Tolerance Enable from Checker 6 */
    volatile uint32_t OOT7EN:1;                    /*  6 Out-of-Tolerance Enable from Checker 7 */
    volatile uint32_t OOT8EN:1;                    /*  7 Out-of-Tolerance Enable from Checker 8 */
    volatile uint32_t rsvd1:24;                    /*  31:8 Reserved */
};

union CHECKEVT4SEL3_REG {
    volatile uint32_t  all;
    struct  CHECKEVT4SEL3_BITS  bit;
};

typedef struct {
    union   ADCCTL1_REG                      ADCCTL1;                       /* ADC Control 1 Register */
    union   ADCCTL2_REG                      ADCCTL2;                       /* ADC Control 2 Register */
    union   ADCBURSTCTL_REG                  ADCBURSTCTL;                   /* ADC Burst Control Register */
    union   ADCINTFLG_REG                    ADCINTFLG;                     /* ADC Interrupt Flag Register */
    union   ADCINTFLGCLR_REG                 ADCINTFLGCLR;                  /* ADC Interrupt Flag Clear Register */
    union   ADCINTOVF_REG                    ADCINTOVF;                     /* ADC Interrupt Overflow Register */
    union   ADCINTOVFCLR_REG                 ADCINTOVFCLR;                  /* ADC Interrupt Overflow Clear Register */
    union   ADCINTSEL1N2_REG                 ADCINTSEL1N2;                  /* ADC Interrupt 1 and 2 Selection Register */
    union   ADCINTSEL3N4_REG                 ADCINTSEL3N4;                  /* ADC Interrupt 3 and 4 Selection Register */
    union   ADCSOCPRICTL_REG                 ADCSOCPRICTL;                  /* ADC SOC Priority Control Register */
    union   ADCINTSOCSEL1_REG                ADCINTSOCSEL1;                 /* ADC Interrupt SOC Selection 1 Register */
    union   ADCINTSOCSEL2_REG                ADCINTSOCSEL2;                 /* ADC Interrupt SOC Selection 2 Register */
    union   ADCSOCFLG1_REG                   ADCSOCFLG1;                    /* ADC SOC Flag 1 Register */
    union   ADCSOCFRC1_REG                   ADCSOCFRC1;                    /* ADC SOC Force 1 Register */
    union   ADCSOCOVF1_REG                   ADCSOCOVF1;                    /* ADC SOC Overflow 1 Register */
    union   ADCSOCOVFCLR1_REG                ADCSOCOVFCLR1;                 /* ADC SOC Overflow Clear 1 Register */
    union   ADCSOC0CTL_REG                   ADCSOC0CTL;                    /* ADC SOC0 Control Register */
    union   ADCSOC1CTL_REG                   ADCSOC1CTL;                    /* ADC SOC1 Control Register */
    union   ADCSOC2CTL_REG                   ADCSOC2CTL;                    /* ADC SOC2 Control Register */
    union   ADCSOC3CTL_REG                   ADCSOC3CTL;                    /* ADC SOC3 Control Register */
    union   ADCSOC4CTL_REG                   ADCSOC4CTL;                    /* ADC SOC4 Control Register */
    union   ADCSOC5CTL_REG                   ADCSOC5CTL;                    /* ADC SOC5 Control Register */
    union   ADCSOC6CTL_REG                   ADCSOC6CTL;                    /* ADC SOC6 Control Register */
    union   ADCSOC7CTL_REG                   ADCSOC7CTL;                    /* ADC SOC7 Control Register */
    union   ADCSOC8CTL_REG                   ADCSOC8CTL;                    /* ADC SOC8 Control Register */
    union   ADCSOC9CTL_REG                   ADCSOC9CTL;                    /* ADC SOC9 Control Register */
    union   ADCSOC10CTL_REG                  ADCSOC10CTL;                   /* ADC SOC10 Control Register */
    union   ADCSOC11CTL_REG                  ADCSOC11CTL;                   /* ADC SOC11 Control Register */
    union   ADCSOC12CTL_REG                  ADCSOC12CTL;                   /* ADC SOC12 Control Register */
    union   ADCSOC13CTL_REG                  ADCSOC13CTL;                   /* ADC SOC13 Control Register */
    union   ADCSOC14CTL_REG                  ADCSOC14CTL;                   /* ADC SOC14 Control Register */
    union   ADCSOC15CTL_REG                  ADCSOC15CTL;                   /* ADC SOC15 Control Register */
    union   ADCSOC16CTL_REG                  ADCSOC16CTL;                   /* ADC SOC16 Control Register */
    union   ADCSOC17CTL_REG                  ADCSOC17CTL;                   /* ADC SOC17 Control Register */
    union   ADCSOC18CTL_REG                  ADCSOC18CTL;                   /* ADC SOC18 Control Register */
    union   ADCSOC19CTL_REG                  ADCSOC19CTL;                   /* ADC SOC19 Control Register */
    union   ADCEVTSTAT_REG                   ADCEVTSTAT;                    /* ADC Event Status Register */
    volatile uint32_t                        rsvd1;                         /* Reserved  */ 
    union   ADCEVTCLR_REG                    ADCEVTCLR;                     /* ADC Event Clear Register */
    volatile uint32_t                        rsvd2;                         /* Reserved  */ 
    union   ADCEVTSEL_REG                    ADCEVTSEL;                     /* ADC Event Selection Register */
    volatile uint32_t                        rsvd3;                         /* Reserved  */ 
    union   ADCEVTINTSEL_REG                 ADCEVTINTSEL;                  /* ADC Event Interrupt Selection Register */
    volatile uint32_t                        rsvd4;                         /* Reserved  */ 
    union   ADCTRIMPN_REG                    ADCTRIMPN;                     /* ADC Offset Trim Register */
    union   ADCCOUNTER_REG                   ADCCOUNTER;                    /* ADC Counter Register */
    union   ADCANACTL_REG                    ADCANACTL;                     /* ADC ANACTL Register */
    union   ADCANATRIM_REG                   ADCANATRIM;                    /* ADC Open and Shorts Detect Register */
    volatile uint32_t                        rsvd5[4];                      /* Reserved  */ 
    union   ADCPPB1CONFIG_REG                ADCPPB1CONFIG;                 /* ADC PPB1 Config Register */
    union   ADCPPB1STAMP_REG                 ADCPPB1STAMP;                  /* ADC PPB1 Sample Delay Time Stamp Register */
    union   ADCPPB1OFFCAL_REG                ADCPPB1OFFCAL;                 /* ADC PPB1 Offset Calibration Register */
    union   ADCPPB1OFFREF_REG                ADCPPB1OFFREF;                 /* ADC PPB1 Offset Reference Register */
    union   ADCPPB1TRIPHI_REG                ADCPPB1TRIPHI;                 /* ADC PPB1 Trip High Register */
    union   ADCPPB1TRIPLO_REG                ADCPPB1TRIPLO;                 /* ADC PPB1 Trip Low/Trigger Time Stamp Register */
    union   ADCPPB2CONFIG_REG                ADCPPB2CONFIG;                 /* ADC PPB2 Config Register */
    union   ADCPPB2STAMP_REG                 ADCPPB2STAMP;                  /* ADC PPB2 Sample Delay Time Stamp Register */
    union   ADCPPB2OFFCAL_REG                ADCPPB2OFFCAL;                 /* ADC PPB2 Offset Calibration Register */
    union   ADCPPB2OFFREF_REG                ADCPPB2OFFREF;                 /* ADC PPB2 Offset Reference Register */
    union   ADCPPB2TRIPHI_REG                ADCPPB2TRIPHI;                 /* ADC PPB2 Trip High Register */
    union   ADCPPB2TRIPLO_REG                ADCPPB2TRIPLO;                 /* ADC PPB2 Trip Low/Trigger Time Stamp Register */
    union   ADCPPB3CONFIG_REG                ADCPPB3CONFIG;                 /* ADC PPB3 Config Register */
    union   ADCPPB3STAMP_REG                 ADCPPB3STAMP;                  /* ADC PPB3 Sample Delay Time Stamp Register */
    union   ADCPPB3OFFCAL_REG                ADCPPB3OFFCAL;                 /* ADC PPB3 Offset Calibration Register */
    union   ADCPPB3OFFREF_REG                ADCPPB3OFFREF;                 /* ADC PPB3 Offset Reference Register */
    union   ADCPPB3TRIPHI_REG                ADCPPB3TRIPHI;                 /* ADC PPB3 Trip High Register */
    union   ADCPPB3TRIPLO_REG                ADCPPB3TRIPLO;                 /* ADC PPB3 Trip Low/Trigger Time Stamp Register */
    union   ADCPPB4CONFIG_REG                ADCPPB4CONFIG;                 /* ADC PPB4 Config Register */
    union   ADCPPB4STAMP_REG                 ADCPPB4STAMP;                  /* ADC PPB4 Sample Delay Time Stamp Register */
    union   ADCPPB4OFFCAL_REG                ADCPPB4OFFCAL;                 /* ADC PPB4 Offset Calibration Register */
    union   ADCPPB4OFFREF_REG                ADCPPB4OFFREF;                 /* ADC PPB4 Offset Reference Register */
    union   ADCPPB4TRIPHI_REG                ADCPPB4TRIPHI;                 /* ADC PPB4 Trip High Register */
    union   ADCPPB4TRIPLO_REG                ADCPPB4TRIPLO;                 /* ADC PPB4 Trip Low/Trigger Time Stamp Register */
    union   ADCINTCYCLE_REG                  ADCINTCYCLE;                   /* ADC Early Interrupt Generation Cycle Register */
    union   ADCINTEN_REG                     ADCINTEN;                      /* ADC Interrupt Enable Register */
    union   ADCDMA_REG                       ADCDMA;                        /* ADC DMA Management Register */
}ADC_REGS;

typedef struct {
    volatile uint32_t                        ADCRESULT0;                    /* ADC Result 0 Register */
    volatile uint32_t                        ADCRESULT1;                    /* ADC Result 1 Register */
    volatile uint32_t                        ADCRESULT2;                    /* ADC Result 2 Register */
    volatile uint32_t                        ADCRESULT3;                    /* ADC Result 3 Register */
    volatile uint32_t                        ADCRESULT4;                    /* ADC Result 4 Register */
    volatile uint32_t                        ADCRESULT5;                    /* ADC Result 5 Register */
    volatile uint32_t                        ADCRESULT6;                    /* ADC Result 6 Register */
    volatile uint32_t                        ADCRESULT7;                    /* ADC Result 7 Register */
    volatile uint32_t                        ADCRESULT8;                    /* ADC Result 8 Register */
    volatile uint32_t                        ADCRESULT9;                    /* ADC Result 9 Register */
    volatile uint32_t                        ADCRESULT10;                   /* ADC Result 10 Register */
    volatile uint32_t                        ADCRESULT11;                   /* ADC Result 11 Register */
    volatile uint32_t                        ADCRESULT12;                   /* ADC Result 12 Register */
    volatile uint32_t                        ADCRESULT13;                   /* ADC Result 13 Register */
    volatile uint32_t                        ADCRESULT14;                   /* ADC Result 14 Register */
    volatile uint32_t                        ADCRESULT15;                   /* ADC Result 15 Register */
    volatile uint32_t                        ADCRESULT16;                   /* ADC Result 12 Register */
    volatile uint32_t                        ADCRESULT17;                   /* ADC Result 13 Register */
    volatile uint32_t                        ADCRESULT18;                   /* ADC Result 14 Register */
    volatile uint32_t                        ADCRESULT19;                   /* ADC Result 15 Register */
    union   ADCPPB1RESULT_REG                ADCPPB1RESULT;                 /* ADC Post Processing Block 1 Result Register  */ 
    union   ADCPPB2RESULT_REG                ADCPPB2RESULT;                 /* ADC Post Processing Block 2 Result Register  */ 
    union   ADCPPB3RESULT_REG                ADCPPB3RESULT;                 /* ADC Post Processing Block 3 Result Register  */ 
    union   ADCPPB4RESULT_REG                ADCPPB4RESULT;                 /* ADC Post Processing Block 4 Result Register  */ 
    union   ADCPPB1SUM_REG                   ADCPPB1SUM;                   /* ADC PPB 1 Final Sum Result Register  */ 
    union   ADCPPB1COUNT_REG                 ADCPPB1COUNT;                 /* ADC PPB1 Final Conversion Count Register */
    volatile uint32_t                        rsvd1;                        /* Reserved  */
    union   ADCPPB2SUM_REG                   ADCPPB2SUM;                   /* ADC PPB 2 Final Sum Result Register  */ 
    union   ADCPPB2COUNT_REG                 ADCPPB2COUNT;                 /* ADC PPB2 Final Conversion Count Register */
    volatile uint32_t                        rsvd2;                        /* Reserved  */
    union   ADCPPB3SUM_REG                   ADCPPB3SUM;                   /* ADC PPB 3 Final Sum Result Register  */ 
    union   ADCPPB3COUNT_REG                 ADCPPB3COUNT;                 /* ADC PPB3 Final Conversion Count Register */
    volatile uint32_t                        rsvd3;                        /* Reserved  */
    union   ADCPPB4SUM_REG                   ADCPPB4SUM;                   /* ADC PPB 4 Final Sum Result Register  */ 
    union   ADCPPB4COUNT_REG                 ADCPPB4COUNT;                 /* ADC PPB4 Final Conversion Count Register */
    volatile uint32_t                        rsvd4;                        /* Reserved  */
    union   ADCPPB1MAX_REG                   ADCPPB1MAX;                   /* ADC PPB 1 Final Max Result Register  */ 
    union   ADCPPB1MAXI_REG                  ADCPPB1MAXI;                  /* ADC PPB 1 Final Max Index Result Register  */ 
    volatile uint32_t                        rsvd5;                        /* Reserved  */
    union   ADCPPB1MIN_REG                   ADCPPB1MIN;                   /* ADC PPB 1 Final Min Result Register  */ 
    union   ADCPPB1MINI_REG                  ADCPPB1MINI;                  /* ADC PPB 1 Final Min Index Result Register  */ 
    volatile uint32_t                        rsvd6;                        /* Reserved  */
    union   ADCPPB2MAX_REG                   ADCPPB2MAX;                   /* ADC PPB 2 Final Max Result Register  */ 
    union   ADCPPB2MAXI_REG                  ADCPPB2MAXI;                  /* ADC PPB 2 Final Max Index Result Register  */ 
    volatile uint32_t                        rsvd7;                        /* Reserved  */
    union   ADCPPB2MIN_REG                   ADCPPB2MIN;                   /* ADC PPB 2 Final Min Result Register  */ 
    union   ADCPPB2MINI_REG                  ADCPPB2MINI;                  /* ADC PPB 2 Final Min Index Result Register  */ 
    volatile uint32_t                        rsvd8;                        /* Reserved  */
    union   ADCPPB3MAX_REG                   ADCPPB3MAX;                   /* ADC PPB 3 Final Max Result Register  */ 
    union   ADCPPB3MAXI_REG                  ADCPPB3MAXI;                  /* ADC PPB 3 Final Max Index Result Register  */ 
    volatile uint32_t                        rsvd9;                        /* Reserved  */
    union   ADCPPB3MIN_REG                   ADCPPB3MIN;                   /* ADC PPB 3 Final Min Result Register  */ 
    union   ADCPPB3MINI_REG                  ADCPPB3MINI;                  /* ADC PPB 3 Final Min Index Result Register  */ 
    volatile uint32_t                        rsvd10;                       /* Reserved  */
    union   ADCPPB4MAX_REG                   ADCPPB4MAX;                   /* ADC PPB 4 Final Max Result Register  */ 
    union   ADCPPB4MAXI_REG                  ADCPPB4MAXI;                  /* ADC PPB 4 Final Max Index Result Register  */ 
    volatile uint32_t                        rsvd11;                       /* Reserved  */
    union   ADCPPB4MIN_REG                   ADCPPB4MIN;                   /* ADC PPB 4 Final Min Result Register  */ 
    union   ADCPPB4MINI_REG                  ADCPPB4MINI;                  /* ADC PPB 4 Final Min Index Result Register  */  
}ADC_RESULT_REGS;

typedef struct{
    union   OOTFLG_REG                       OOTFLG;                       /*  Checker Out-of-Tolerance Flag Register*/
    union   OOTFLGCLR_REG                    OOTFLGCLR;                    /*  Checker Out-of-Tolerance Flag Clear Register*/
    union   RES1OVF_REG                      RES1OVF;                      /*  Checker Overflow Result 1  Flag Register*/
    union   RES1OVFCLR_REG                   RES1OVFCLR;                   /*  Checker Overflow Result 1  Flag Clear Register*/
    union   RES2OVF_REG                      RES2OVF;                      /*  Checker Overflow Result 2 Flag Register*/ 
    union   RES2OVFCLR_REG                   RES2OVFCLR;                   /*  Checker Overflow Result 2  Flag Clear Register*/
    union   CHECKINTFLG_REG                  CHECKINTFLG;                  /*  Checker Interrupt Flag Register */
    volatile uint32_t                        rsvd1;                        /*  Reserved */
    union   CHECKINTFLGCLR_REG               CHECKINTFLGCLR;               /*  Checker Interrupt Flag Clear Register */
    volatile uint32_t                        rsvd2;                        /*  Reserved */
    union   CHECKINTSEL1_REG                 CHECKINTSEL1;                 /*  Checker Interrupt Source Select Register 1 */
    union   CHECKINTSEL2_REG                 CHECKINTSEL2;                 /*  Checker Interrupt Source Select Register 2 */
    union   CHECKINTSEL3_REG                 CHECKINTSEL3;                 /*  Checker Interrupt Source Select Register 3 */
    volatile uint32_t                        rsvd3[2];                     /*  Reserved */
    union   CHECKEVT1SEL1_REG                CHECKEVT1SEL1;                /*  Checker X-Bar EVT1 Source Select Register 1 */
    union   CHECKEVT1SEL2_REG                CHECKEVT1SEL2;                /*  Checker X-Bar EVT1 Source Select Register 2 */
    union   CHECKEVT1SEL3_REG                CHECKEVT1SEL3;                /*  Checker X-Bar EVT1 Source Select Register 3 */
    volatile uint32_t                        rsvd4[2];                     /*  Reserved */
    union   CHECKEVT2SEL1_REG                CHECKEVT2SEL1;                /*  Checker X-Bar EVT2 Source Select Register 1 */
    union   CHECKEVT2SEL2_REG                CHECKEVT2SEL2;                /*  Checker X-Bar EVT2 Source Select Register 2 */
    union   CHECKEVT2SEL3_REG                CHECKEVT2SEL3;                /*  Checker X-Bar EVT2 Source Select Register 3 */
    volatile uint32_t                        rsvd5[2];                     /*  Reserved */
    union   CHECKEVT3SEL1_REG                CHECKEVT3SEL1;                /*  Checker X-Bar EVT3 Source Select Register 1 */
    union   CHECKEVT3SEL2_REG                CHECKEVT3SEL2;                /*  Checker X-Bar EVT3 Source Select Register 2 */
    union   CHECKEVT3SEL3_REG                CHECKEVT3SEL3;                /*  Checker X-Bar EVT3 Source Select Register 3 */
    volatile uint32_t                        rsvd6[2];                     /*  Reserved */
    union   CHECKEVT4SEL1_REG                CHECKEVT4SEL1;                /*  Checker X-Bar EVT4 Source Select Register 1 */
    union   CHECKEVT4SEL2_REG                CHECKEVT4SEL2;                /*  Checker X-Bar EVT4 Source Select Register 2 */
    union   CHECKEVT4SEL3_REG                CHECKEVT4SEL3;                /*  Checker X-Bar EVT4 Source Select Register 3 */
}ADC_SAFECHECK_INTEVT_REGS;

 typedef struct{
    union   CHECKCONFIG_REG                  CHECKCONFIG;                  /*  ADC Check Configuration Register */
    volatile uint32_t                        rsvd1;                        /*  Reserved */
    union   CHECKSTATUS_REG                  CHECKSTATUS;                  /*  ADC Check Status Register */
    volatile uint32_t                        rsvd2;                        /*  Reserved */
    union   ADCRESSEL1_REG                   ADCRESSEL1;                   /*  ADC Check 1 Select Register */
    volatile uint32_t                        rsvd3;                        /*  Reserved */
    union   ADCRESSEL2_REG                   ADCRESSEL2;                   /*  ADC Check 2 Select Register */
    volatile uint32_t                        rsvd4;                        /*  Reserved */
    union   TOLERANCE_REG                    TOLERANCE;                    /*  ADC Check Tolerance Register */
    volatile uint32_t                        rsvd5[2];                     /*  Reserved */
    union   CHECKRESULT1_REG                 CHECKRESULT1;                 /*  ADC Check Captured Result 1 */ 
    union   CHECKRESULT2_REG                 CHECKRESULT2;                 /*  ADC Check Captured Result 2 */ 
}ADC_SAFECHECK_REGS;

/* ADC TI name */
#define AdcaRegs              ((ADC_REGS*)ADCA_BASE)
#define AdcbRegs              ((ADC_REGS*)ADCB_BASE)
#define AdccRegs              ((ADC_REGS*)ADCC_BASE)
#define AdcdRegs              ((ADC_REGS*)ADCD_BASE)
#define AdcaResultRegs        ((ADC_RESULT_REGS*)ADCARESULT_BASE)
#define AdcbResultRegs        ((ADC_RESULT_REGS*)ADCBRESULT_BASE)
#define AdccResultRegs        ((ADC_RESULT_REGS*)ADCCRESULT_BASE)
#define AdcdResultRegs        ((ADC_RESULT_REGS*)ADCDRESULT_BASE)

#ifdef __cplusplus
}
#endif

#endif  /* __NS800RT7XXX_TI_ADC_H__ */
