
#include <stdbool.h>
#include <stm8s.h>
#include "main.h"
#include "milis.h"

void init(void)
{
    CLK_HSIPrescalerConfig(CLK_PRESCALER_HSIDIV1);
    init_milis();

    GPIOINIT(LED, GPIO_MODE_OUT_PP_LOW_SLOW);
    GPIOINIT(BTN, GPIO_MODE_IN_PU_NO_IT);
}

int main(void)
{
    bool stav;
    bool stabilni_stav;
    uint32_t time;

    init();

    stav = PUSH(BTN);
    stabilni_stav = stav;
    time = milis();

    while (1) {

        stav = PUSH(BTN);

        if (stav != stabilni_stav) {
            if (milis() - time >= 20) {
                stabilni_stav = stav;

                // Prepnuti LED pri uvolneni tlacitka
                if (stabilni_stav == false) {
                    REVERSE(LED);
                }
            }
        }
        else {
            time = milis();
        }
    }
}

/*------------------------------- Assert -----------------------------------*/
#include "__assert__.h"
