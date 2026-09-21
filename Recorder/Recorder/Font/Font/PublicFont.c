
#include "PublicFont.h"

/*************************************************************************
* binary search
*************************************************************************/
static S32 BSearch(GUI_CONST GUIChar_Prop GUI_PTR *st[], U16 len, U16 c)
{
  U16 mid=0, low = 0, high = len - 1;
	
	if(__NULL_ == st || __NULL_ == *st)
	{
		 return __NULL_;
  }
	
  while((low <= high) && (__NULL_ != st[mid]))
	{
     mid = (low + high) / 2;
     if(c < st[mid]->Code)
		 {
	       high = mid - 1;
		 }
     else if(c > st[mid]->Code)
		 {
	       low = mid + 1;
		 }
     else 
		 { 
			   return mid;//mid;
		 }
  }
	
  return -1;
}

/*************************************************************************
* binary search
*************************************************************************/
static S32 BSearchVH(GUI_CONST GUIChar_PropVH GUI_PTR *st, U16 len, U16 c)
{
  S32 mid=0, low = 0, high = len - 1;
	
	if(__NULL_ == st)
	{
		 return __NULL_;
  }
	
  while((low <= high) && (__NULL_ != st[mid].Info))
	{
     mid = (low + high) / 2;
     if(c < st[mid].Info->Code)
		 {
	       high = mid - 1;
		 }
     else if(c > st[mid].Info->Code)
		 {
	       low = mid + 1;
		 }
     else 
		 { 
			   return mid;
		 }
  }
	
  return -1;
}

/*************************************************************************
* Find a char in font and return information.
*************************************************************************/
GUI_CONST GUIChar_Prop GUI_PTR* GUI_FindChar(GUI_CONST GUIFont_Prop GUI_PTR *pFont, U16 c)
{
	 S32 Find = 0;
	
   if((pFont->FontType & FONT_TYPE_VH) == FONT_TYPE_VH) 
	 {
		   if((Find = BSearchVH(pFont->pp.ppFontCharsVH, pFont->NumChars, c)) != -1)
			 {
				   return pFont->pp.ppFontCharsVH[Find].Info;
       }				 
	 }
	 else
	 {
		   if((Find = BSearch(pFont->pp.ppFontChars, pFont->NumChars, c)) != -1)
			 {
				   return pFont->pp.ppFontChars[Find];
       }
   }
	 
	 return __NULL_;                     /* for avoid compiler warning. */
}

/*************************************************************************
* Get Yoffset.
*************************************************************************/
S16 GetYoffset(GUI_CONST GUIFont_Prop GUI_PTR *pFont, U16 c)
{
	S32 Find = 0;
	
  if((pFont->FontType & FONT_TYPE_VH) == FONT_TYPE_VH) 
	{
	   if((Find = BSearchVH(pFont->pp.ppFontCharsVH, pFont->NumChars, c)) != -1)
		 {
			   return pFont->pp.ppFontCharsVH[Find].Yoffset;
     }				 
	}

	return 0;
}

/*************************************************************************
* Get height of char.
*************************************************************************/
U8 GetCharHeight(GUI_CONST GUIFont_Prop GUI_PTR *pFont,U16 c)
{
	S32 Find = 0;
	
  if((pFont->FontType & FONT_TYPE_VH) == FONT_TYPE_VH) 
	{
	   if((Find = BSearchVH(pFont->pp.ppFontCharsVH, pFont->NumChars, c)) != -1)
		 {
			   return pFont->pp.ppFontCharsVH[Find].Height;
     }				 
	}

	return 0;
}

/*************************************************************************
* Find a char in font and return length to pixel.
*************************************************************************/
U8 GUI_GetCharLen(GUI_CONST GUIFont_Prop GUI_PTR *pFont, U16 c)
{
	 /* if space */
	GUI_CONST GUIChar_Prop GUI_PTR *pCharInfo = GUI_FindChar(pFont, c);
  return (__NULL_ != pCharInfo) ? /*pCharInfo->Len*/pCharInfo->Xadvance : 0;
}

/*************************************************************************
* Font Init
*************************************************************************/
void FontInit()
{
    GUI_Rect r;
    r.x0= 0;
    r.y0= 0;
    r.x1= LCD_LENGTH-1;
    r.y1= LCD_HEIGHT-1;
    SetGUIClipRect(r);
}
