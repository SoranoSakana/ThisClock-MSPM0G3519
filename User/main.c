#include "ti_msp_dl_config.h"
#include "bsp.h"
#include "oled_bmp.h"

int main(void)
{
    SYSCFG_DL_init();
	OLED_Init();
	OLED_Clear();
    OLED_DrawBMP(0,0,128,8,bmp_clockIcon);
    
    OLED_RollUpBMP(bmp_clockIcon, bmp_watchIcon);
    OLED_RollUpBMP(bmp_watchIcon, bmp_settingIcon);
    OLED_RollDownBMP(bmp_watchIcon, bmp_settingIcon);
    OLED_RollDownBMP(bmp_clockIcon, bmp_watchIcon);
	
    while (1) {
        
    }
}

