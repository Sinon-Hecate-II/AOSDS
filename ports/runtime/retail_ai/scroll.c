/* AiBuild_BuyAtSite retains its original two-step purchase lifecycle. */
#include "retail_ai_host.h"
#include "camera_state.h"
void PortRetailAi_ScrollToSite(int x,int y){(void)port_camera_scroll_tile(x,y,1);}
int PortRetailAi_ScrollPending(void){return port_camera_busy();}
