#include "./run.h"
#include "../../esc.h"
#include <cstdio>

#ifdef __cplusplus
extern "C" {
#endif

void run() {
    ESC esc(&htim2, TIM_CHANNEL_1);

    esc.setOutput(0);
    HAL_Delay(5'000);

    for (int i = 0; i < 100; i++) {
    	esc.setOutput(i * 0.01f);
     	HAL_Delay(100);
    }

    esc.setOutput(0);
}

#ifdef __cplusplus
}
#endif
