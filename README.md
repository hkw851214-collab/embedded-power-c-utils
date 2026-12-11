# Embedded Power & Control C Utilities (`ee_control_utils.h`)

Lightweight, deterministic, zero-allocation C99 inline helpers for embedded power electronics and digital control firmware (TI C2000, STM32, Infineon AURIX/XMC).

All filter coefficients, PI gains, PWM timer counts, CAN bit-timings, and NTC lookup tables used with this header can be generated directly in your browser using the free interactive calculators at **[EE Toolkit (ee.s2tool.com)](https://ee.s2tool.com/en/index.html)**.

- 🌐 **Languages:** [English](https://ee.s2tool.com/en/index.html) | [한국어](https://ee.s2tool.com/index.html) | [日本語](https://ee.s2tool.com/ja/index.html) | [Deutsch](https://ee.s2tool.com/de/index.html)

---

## Interactive Web Calculators & Code Generators

| Category | Tool | Direct Link |
| :--- | :--- | :--- |
| **Firmware & Control** | 1st-Order Digital IIR LPF (Fixed/Float C Code) | [Open Calculator →](https://ee.s2tool.com/en/digital-lpf.html) |
| **Firmware & Control** | PI Controller Gain & Phase Margin Tuner | [Open Calculator →](https://ee.s2tool.com/en/pi-tuning.html) |
| **Firmware & Control** | NTC Thermistor ADC & C LUT Generator | [Open Calculator →](https://ee.s2tool.com/en/ntc-adc.html) |
| **Firmware & Control** | PWM Resolution & Dead-Time (TBPRD / ARR) | [Open Calculator →](https://ee.s2tool.com/en/pwm-deadtime.html) |
| **Firmware & Control** | CAN / CAN-FD Bit Timing & Sample Point | [Open Calculator →](https://ee.s2tool.com/en/can-timing.html) |
| **Power Converters** | Dual Active Bridge (DAB) Power & ZVS Region Map | [Open Calculator →](https://ee.s2tool.com/en/dab-zvs.html) |
| **Power Converters** | LLC Resonant Converter FHA Gain Curve | [Open Calculator →](https://ee.s2tool.com/en/llc-resonant.html) |
| **Power Converters** | 3-Phase Vienna Rectifier & Boost Inductor | [Open Calculator →](https://ee.s2tool.com/en/vienna-rectifier.html) |
| **Power Devices** | MOSFET Conduction/Switching Loss & Heatsink ($T_j$) | [Open Calculator →](https://ee.s2tool.com/en/mosfet-loss.html) |
| **Power Devices** | Gate Driver $R_g$ & Drive Power | [Open Calculator →](https://ee.s2tool.com/en/gate-driver.html) |
| **Analog & PCB** | Shunt Current Sensing & MCU ADC Scaling | [Open Calculator →](https://ee.s2tool.com/en/shunt-sense.html) |
| **Analog & PCB** | IPC-2221 PCB Trace Width & Temperature Rise | [Open Calculator →](https://ee.s2tool.com/en/pcb-trace.html) |

*(Full suite of 27 calculators available at [ee.s2tool.com/en](https://ee.s2tool.com/en/index.html))*

---

## Quick Usage Example

```c
#include "ee_control_utils.h"

/* Generated via [https://ee.s2tool.com/en/ntc-adc.html](https://ee.s2tool.com/en/ntc-adc.html) (10k B3435, 12-bit) */
static const uint16_t g_ntc_lut[15] = {
    3612, 3416, 3161, 2852, 2502,
    2134, 1773, 1441, 1152,  911,
     715,  560,  439,  345,  273
};

void Control_ISR_10kHz(uint16_t raw_ntc_adc, float i_ref, float i_meas)
{
    static EE_DLPF_t i_filt;
    static EE_PI_t   i_pi;
    static uint8_t   initialized = 0U;

    if (initialized == 0U) {
        EE_DLPF_Init(&i_filt, 0.15f, 0.0f);
        EE_PI_Init(&i_pi, 0.8f, 120.0f, 0.0001f, -0.95f, 0.95f);
        initialized = 1U;
    } else {
        /* Already initialized */
    }

    float i_clean = EE_DLPF_Update(&i_filt, i_meas);
    float duty_cmd = EE_PI_Update(&i_pi, i_ref, i_clean);
    float heatsink_c = EE_NTC_LutToTempC(raw_ntc_adc, g_ntc_lut, 15U, -20.0f, 10.0f);

    (void)duty_cmd;
    (void)heatsink_c;
}
