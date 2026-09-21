#ifndef _GUI_AA_H__
#define _GUI_AA_H__

#ifdef __cplusplus
extern "C" {
#endif
 
#include "PortGUI.h"
  
GUI_TYPE_COLOR AA4Pixel(GUI_TYPE_COLOR BkColor , GUI_TYPE_COLOR Color , U8 Intens);
GUI_TYPE_COLOR AA8Pixel(GUI_TYPE_COLOR BkColor , GUI_TYPE_COLOR Color , U8 Intens); 
  
#ifdef __cplusplus
}
#endif

#endif
  
