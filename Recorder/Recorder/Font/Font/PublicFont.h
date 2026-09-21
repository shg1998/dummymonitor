#ifndef __PUBLIC_FONT_H_
#define __PUBLIC_FONT_H_


#ifdef __cplusplus
extern "C" {
#endif

//#include "RTL.h"
#include "PortGUI.h"
#include "FontStruct.h"

#define FONT_BUFF_SCALE            2
#define	REC_MAX_NUM_LINE		   (108)//(216)//*8     //tedad byte dar har soton
#define	REC_MAX_PIXEL_IN_LINE	   (GUI_LCD_LENGTH/8*FONT_BUFF_SCALE)//(125*FONT_BUFF_SCALE)
#define REC_MAX_NUM_COL            (REC_MAX_PIXEL_IN_LINE*/*8*/8)///8)  // /8 => for convert bit tobyte
//#define REC_MAX_WIDTH_PIXEL_CHAR   40
//extern U8 RecBitMapBuff[][REC_MAX_NUM_COL];
extern U8 sendRecBitMapBuff[][REC_MAX_NUM_COL*FONT_BUFF_SCALE];

void FontInit();
void clearFontBuff();
GUI_CONST GUIChar_Prop GUI_PTR* GUI_FindChar(GUI_CONST GUIFont_Prop GUI_PTR *pFont, U16 c);
U8 GUI_GetCharLen(GUI_CONST GUIFont_Prop GUI_PTR *pFont, U16 c);

#ifdef __cplusplus
}
#endif
	
#endif

	
