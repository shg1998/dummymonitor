#ifndef __PERSIAN_LANGUAGHE_H_
#define __PERSIAN_LANGUAGHE_H_


#ifdef __cplusplus
extern "C" {
#endif

//#include "RTL.h"
#include "FontStruct.h"
	
U32 PixlSizeTxtPE(GUI_CONST GUIFont_Prop GUI_PTR *pFont, GUI_CONST char GUI_PTR *str, U16 Len);	
U16 EncodePE(GUI_CONST char GUI_PTR *str, U8 frstStr);
U8 IsPerArabic(GUI_UC_TYPE c);
	
#ifdef __cplusplus
}
#endif
	
#endif
	
	