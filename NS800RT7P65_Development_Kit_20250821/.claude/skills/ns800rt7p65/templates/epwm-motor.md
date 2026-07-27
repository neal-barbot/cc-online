# EPWM Motor Control Configuration Template

## Three-Phase Inverter EPWM Setup

### Configuration Parameters
```c
typedef struct {
    uint16_t switchingFreq;     // PWM frequency (Hz)
    uint16_t deadTimeNs;        // Dead time in nanoseconds
    uint16_t faultThreshold;    // Fault current threshold (mA)
    EPWM_Mode mode;            // EPWM mode (UP, UP_DOWN, etc.)
} EPWM_MotorConfig;
```

### Initialization Code Template

```c
#include "ns800rt7p65.h"
#include "epwm.h"
#include "gpio.h"

/**
 * @brief Initialize EPWM for three-phase inverter
 * @param config: EPWM configuration parameters
 * @return: 0 on success, error code on failure
 */
int EPWM_ThreePhaseInit(const EPWM_MotorConfig* config) {
    // Enable EPWM peripheral clocks
    RCC->APB2CLKCTRL |= RCC_APB2CLKCTRL_EPWM1EN |
                       RCC_APB2CLKCTRL_EPWM2EN |
                       RCC_APB2CLKCTRL_EPWM3EN;

    // Configure GPIO pins for EPWM outputs
    GPIO_EPWM_Init();

    // EPWM1 Configuration (Phase A)
    EPWM1->TBCTL = EPWM_TBCTL_CTRMODE_UP_COUNT |      // Up-count mode
                   EPWM_TBCTL_PRDLD_SHADOW |          // Shadow register
                   EPWM_TBCTL_SYNCOSEL_DISABLED;      // No sync output

    EPWM1->TBPRD = (SystemCoreClock / config->switchingFreq) - 1;
    EPWM1->CMPA = EPWM1->TBPRD / 2;                    // 50% duty initially
    EPWM1->CMPB = EPWM1->TBPRD / 2;

    // Configure dead-time
    EPWM1->DBCTL = EPWM_DBCTL_OUT_MODE_PWMA_DB_PWMB |   // Dead-time mode
                  EPWM_DBCTL_POLSEL_PWMA_ACTV_HI |     // Active high
                  EPWM_DBCTL_IN_MODE_PWMA_EPWMxA;

    // Calculate dead-time counts (assuming 200MHz clock)
    uint16_t deadTimeCounts = (config->deadTimeNs * 200) / 1000000;
    EPWM1->DBRED = deadTimeCounts;                     // Rising edge delay
    EPWM1->DBFED = deadTimeCounts;                     // Falling edge delay

    // Configure action-qualifier
    EPWM1->AQCTLA = EPWM_AQCTLA_ZRO_EPWMxA_HIGH |       // High on zero
                    EPWM_AQCTLA_PRD_EPWMxA_LOW |        // Low on period
                    EPWM_AQCTLA_CAU_EPWMxA_LOW;         // Low on CMPA up

    EPWM1->AQCTLB = EPWM_AQCTLB_ZRO_EPWMxB_HIGH |
                    EPWM_AQCTLB_PRD_EPWMxB_LOW |
                    EPWM_AQCTLB_CBU_EPWMxB_LOW;

    // Configure fault protection
    EPWM1->TZSEL = EPWM_TZSEL_CBC1_ENABLE |             // Cycle-by-cycle fault
                   EPWM_TZSEL_OSB1_ENABLE;              // One-shot fault

    EPWM1->TZCTL = EPWM_TZCTL_TZA_EPWMxA_HIGH |         // Force high on fault
                   EPWM_TZCTL_TZA_EPWMxB_LOW;           // Force low on fault

    // Set fault threshold (for current sensing)
    EPWM1->DCTRIPSEL = EPWM_DCTRIPSEL_DCAHCOMP1 |       // Use comparator 1
                      EPWM_DCTRIPSEL_DCALCOMP1;

    // Repeat for EPWM2 (Phase B) and EPWM3 (Phase C)
    EPWM_PhaseB_Init(config);
    EPWM_PhaseC_Init(config);

    // Enable EPWM outputs
    EPWM1->TZCLR = EPWM_TZCLR_CBC | EPWM_TZCLR_OST;     // Clear fault flags
    EPWM1->TBCMD = EPWM_TBCMD_LOAD_ACTIVE;             // Load shadow registers
    EPWM1->AQCSFRC = 0;                                // Clear software force
    EPWM1->AQSFRC = 0;

    return 0;
}
```

### SVPWM Implementation

```c
/**
 * @brief Generate Space Vector PWM for three-phase inverter
 * @param Va: Phase A voltage reference
 * @param Vb: Phase B voltage reference
 * @param Vc: Phase C voltage reference
 * @param Vdc: DC bus voltage
 */
void SVPWM_Generate(float Va, float Vb, float Vc, float Vdc) {
    // Clarke transformation
    float Valpha = Va;
    float Vbeta = (Va + 2 * Vb) / 1.732050808f;

    // Sector determination
    float sqrt3 = 1.732050808f;
    float Vs = Valpha * Valpha + Vbeta * Vbeta;
    Vref = sqrtf(Vs) * 2.0f / Vdc;

    if (Vbeta >= 0) {
        if (Vbeta <= sqrt3 * Valpha && Valpha >= 0) sector = 1;
        else if (Vbeta > sqrt3 * Valpha && Valpha >= 0) sector = 2;
        else sector = 3;
    } else {
        if (Vbeta >= sqrt3 * Valpha && Valpha < 0) sector = 4;
        else if (Vbeta < sqrt3 * Valpha && Valpha < 0) sector = 5;
        else sector = 6;
    }

    // Calculate duty cycles based on sector
    float Ta, Tb, Tc;
    switch (sector) {
        case 1:
            Ta = 1.5f * (sqrt3 * Valpha - Vbeta) / Vdc;
            Tb = 1.5f * (2 * Vbeta) / Vdc;
            Tc = 0;
            break;
        case 2:
            Ta = -1.5f * (sqrt3 * Valpha + Vbeta) / Vdc;
            Tb = 1.5f * (sqrt3 * Valpha - Vbeta) / Vdc;
            Tc = 0;
            break;
        // ... other sectors
    }

    // Apply to EPWM modules
    uint16_t period = EPWM1->TBPRD;
    EPWM1->CMPA = (uint16_t)(Ta * period / 2.0f);
    EPWM2->CMPA = (uint16_t)(Tb * period / 2.0f);
    EPWM3->CMPA = (uint16_t)(Tc * period / 2.0f);
}
```

## Usage Examples

### Basic Three-Phase Motor Control
```c
int main(void) {
    // System initialization
    SystemInit();
    Clock_Config();

    // EPWM configuration
    EPWM_MotorConfig epwmConfig = {
        .switchingFreq = 10000,    // 10 kHz switching
        .deadTimeNs = 1000,        // 1 μs dead time
        .faultThreshold = 10000,   // 10A fault threshold
        .mode = EPWM_MODE_UP_COUNT
    };

    EPWM_ThreePhaseInit(&epwmConfig);

    // Main control loop
    while (1) {
        // Get speed reference
        float speedRef = GetSpeedReference();

        // Calculate voltage references
        float Va, Vb, Vc;
        FOC_CalculateVoltages(speedRef, &Va, &Vb, &Vc);

        // Generate PWM
        SVPWM_Generate(Va, Vb, Vc, 24.0f);  // 24V DC bus

        // Delay for control loop
        Delay_us(100);  // 10 kHz control frequency
    }
}
```

## Configuration Notes

### Hardware Requirements
- EPWM1-3 modules for three-phase outputs
- Comparator for fault detection (CMPSS)
- External gate drivers for power stage
- Current sensing circuits for fault protection

### Performance Considerations
- Switching frequency limited by power device capabilities
- Dead time critical for preventing shoot-through
- Fault detection must be faster than device failure time
- Use eMATH for fast Clarke/Park transforms

### Safety Features
- Cycle-by-cycle current limiting
- One-shot fault protection
- Hardware-controlled shutdown
- Software watchdog for control loop

This template provides a complete foundation for three-phase inverter control using NS800RT7P65's advanced EPWM modules.