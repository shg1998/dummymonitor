#ifndef __LANGUAGHE_H_
#define __LANGUAGHE_H_


#ifdef __cplusplus
extern "C" {
#endif

//#include "RTL.h"
//#include "PortGui.h"
#include "FontStruct.h"

#define __LF_      0xA
#define __CR_      0xD
  
#define LANGUAGE_UNKNOWN         0
#define LANGUAGE_PERSIAN_ARABIC  1
#define LANGUAGE_BASIC_LAYIN     2
#define LANGUAGE_NUM_SYMBOL      3
	
U32 GUI_GetPixelSizeText(GUI_CONST GUIFont_Prop GUI_PTR *pFont, GUI_CONST char GUI_PTR *str, U16 Len);
U16 GUI_GetCharInCurPos(GUI_CONST GUIFont_Prop GUI_PTR *pFont, GUI_CONST char GUI_PTR **str, U16 charPos);
U32 GUI_GetCharCursorPos(GUI_CONST GUIFont_Prop GUI_PTR *pFont, GUI_CONST char GUI_PTR *str, U16 Len, U8 *GUI_CONST pIsRTL);
	
#ifdef __cplusplus
}
#endif
	
#endif
	
	