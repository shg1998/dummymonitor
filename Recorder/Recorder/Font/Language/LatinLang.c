#include "LatinLang.h"
#include "PublicFont.h"
#include "Unicode.h"

/*************************************************************************
*	
*************************************************************************/
U32 PixlSizeTxtEN(GUI_CONST GUIFont_Prop GUI_PTR *pFont, GUI_CONST char GUI_PTR *str, U16 Len)
{
	U32 PixelSize=0;
	if(__NULL_ == str)
	{
		 return 0;
  }
	
	for(; (*str) && (Len>0); Len--)
	{
		 PixelSize += GUI_GetCharLen(pFont, Unicode_GetChar(str));
		 str += Unicode_GetCharNumByte(*str);	
	}
	
	return PixelSize;
}



