//
// Included Files
//
#include "driverlib.h"
#include "device.h"
#include "board.h"
#include "math.h"
#include "stdint.h"

#define DAC_MAX_COUNT   4095.0f
#define DAC_VREF        3.3f
#define PI_F            3.14159265358979323846f

static inline float clampf(float x, float xmin, float xmax)
{
    if(x < xmin) return xmin;
    if(x > xmax) return xmax;
    return x;
}

static inline uint16_t volts_to_dac(float v)
{
    v = clampf(v, 0.0f, DAC_VREF);
    return (uint16_t)((v / DAC_VREF) * DAC_MAX_COUNT + 0.5f);
}

float vcf_voltage_from_f0(float f0_hz, float Kfb)
{
    const float IS   = 2.52e-9f;
    const float n    = 1.752f;
    const float VT   = 0.02585f;
    const float Rs   = 0.568f;

    const float Cf   = 1.5e-9f;
    const float Kv   = 1.0f / 3.0f;
    const float Voff = 1.75f;

    float A  = 3.0f + 2.0f * Kfb;

    float x0 = 8.0f / (sqrtf(A*A + 16.0f) + A);

    float rD = sqrtf(x0) / (2.0f * PI_F * f0_hz * Cf);

    float rEff = rD - Rs;

    if(rEff <= 0.0f)
        return 2.75f;   // frequência acima da faixa prática

    float vcf = (3.0f * n * VT / Kv) *
                logf((n * VT) / (IS * rEff))
                - Voff;

    return clampf(vcf, 0.0f, 2.75f);
}

float vca_voltage_from_gain(float gain_lin)
{
    const float IS   = 2.52e-9f;
    const float n    = 1.752f;
    const float VT   = 0.02585f;
    const float Rs   = 0.568f;

    const float Rdiv = 10.0e3f;
    const float Kvd  = 22.0f / 47.0f;
    const float Voff = 3.25f;

    const float Gi   = 4.7f / (220.0f + 4.7f);
    const float Go1  = 1.0f + 150.0f / 10.0f;
    const float Go2  = 1.0f + 150.0f / 10.0f;

    float Gmax = Gi * Go1 * Go2;

    float h = gain_lin / Gmax;

    h = clampf(h, 1.0e-6f, 0.999f);

    float rD = (h * Rdiv) / (1.5f * (1.0f - h));

    float rEff = rD - Rs;

    if(rEff <= 0.0f)
        return 0.0f;   // ganho abaixo da faixa prática

    float vca = Voff -
                (3.0f * n * VT / Kvd) *
                logf((n * VT) / (IS * rEff));

    return clampf(vca, 0.0f, 1.6f);
}

float gain_db_to_lin(float gain_db)
{
    return powf(10.0f, gain_db / 20.0f);
}

//
// Main
//

volatile float g_f0 = 2500.0f;    // Hz
volatile float g_gain = 1.0f;     // V/V

void main(void)
{
    Device_init();

    Interrupt_initModule();
    Interrupt_initVectorTable();

    Board_init();

    EINT;
    ERTM;
    float vcf;
    float vca;
    
    while(1)
    {
        vcf = vcf_voltage_from_f0(g_f0, 4.0f);
        vca = vca_voltage_from_gain(g_gain);

        DAC_setShadowValue(VCF_BASE, volts_to_dac(vcf));
        DAC_setShadowValue(VCA_BASE, volts_to_dac(vca));
    }
}