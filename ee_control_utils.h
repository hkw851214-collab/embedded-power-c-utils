#ifndef EE_CONTROL_UTILS_H
#define EE_CONTROL_UTILS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================================
 * 1. 1st-Order IIR Digital Low-Pass Filter
 *    Interactive Coefficient Calculator: https://ee.s2tool.com/en/digital-lpf.html
 * ============================================================================ */
typedef struct {
    float alpha;
    float out;
} EE_DLPF_t;

static inline void EE_DLPF_Init(EE_DLPF_t *filt, float alpha, float initial_val)
{
    if (filt != (EE_DLPF_t *)0) {
        if (alpha < 0.0f) {
            filt->alpha = 0.0f;
        } else if (alpha > 1.0f) {
            filt->alpha = 1.0f;
        } else {
            filt->alpha = alpha;
        }
        filt->out = initial_val;
    } else {
        /* Null pointer: no operation */
    }
}

static inline float EE_DLPF_Update(EE_DLPF_t *filt, float input)
{
    float result = 0.0f;

    if (filt != (EE_DLPF_t *)0) {
        filt->out = filt->out + (filt->alpha * (input - filt->out));
        result = filt->out;
    } else {
        result = input;
    }

    return result;
}

/* ============================================================================
 * 2. Discrete PI Controller with Clamping Anti-Windup
 *    Interactive Gain & Phase Margin Tuner: https://ee.s2tool.com/en/pi-tuning.html
 * ============================================================================ */
typedef struct {
    float kp;
    float ki_ts;    /* Pre-multiplied Ki * Ts for ISR speed */
    float integ;
    float out_min;
    float out_max;
} EE_PI_t;

static inline void EE_PI_Init(EE_PI_t *pi, float kp, float ki, float ts, float out_min, float out_max)
{
    if (pi != (EE_PI_t *)0) {
        pi->kp = kp;
        pi->ki_ts = ki * ts;
        pi->integ = 0.0f;
        pi->out_min = out_min;
        pi->out_max = out_max;
    } else {
        /* Null pointer: no operation */
    }
}

static inline float EE_PI_Update(EE_PI_t *pi, float ref, float fdbk)
{
    float out = 0.0f;

    if (pi != (EE_PI_t *)0) {
        float err = ref - fdbk;
        float prop = pi->kp * err;
        float integ_cand = pi->integ + (pi->ki_ts * err);
        float sum = prop + integ_cand;

        if (sum > pi->out_max) {
            out = pi->out_max;
        } else if (sum < pi->out_min) {
            out = pi->out_min;
        } else {
            pi->integ = integ_cand;
            out = sum;
        }
    } else {
        out = 0.0f;
    }

    return out;
}

/* ============================================================================
 * 3. NTC Thermistor ADC Lookup Table Interpolation (Descending ADC Order)
 *    Interactive C LUT Generator: https://ee.s2tool.com/en/ntc-adc.html
 * ============================================================================ */
static inline float EE_NTC_LutToTempC(
    uint16_t adc_raw,
    const uint16_t *lut,
    uint16_t lut_size,
    float min_temp_c,
    float step_temp_c)
{
    float temp_c = min_temp_c;

    if ((lut != (const uint16_t *)0) && (lut_size >= 2U)) {
        if (adc_raw >= lut[0]) {
            temp_c = min_temp_c;
        } else if (adc_raw <= lut[lut_size - 1U]) {
            temp_c = min_temp_c + (step_temp_c * (float)(lut_size - 1U));
        } else {
            uint16_t idx = 0U;
            uint16_t found = 0U;

            for (idx = 0U; idx < (lut_size - 1U); idx++) {
                if ((adc_raw <= lut[idx]) && (adc_raw >= lut[idx + 1U])) {
                    uint16_t span = lut[idx] - lut[idx + 1U];
                    float frac = 0.0f;

                    if (span > 0U) {
                        frac = (float)(lut[idx] - adc_raw) / (float)span;
                    } else {
                        frac = 0.0f;
                    }
                    temp_c = min_temp_c + (step_temp_c * ((float)idx + frac));
                    found = 1U;
                    break;
                } else {
                    /* Continue scanning */
                }
            }

            if (found == 0U) {
                temp_c = min_temp_c;
            } else {
                /* Valid temperature computed */
            }
        }
    } else {
        temp_c = min_temp_c;
    }

    return temp_c;
}

#ifdef __cplusplus
}
#endif

#endif /* EE_CONTROL_UTILS_H */
