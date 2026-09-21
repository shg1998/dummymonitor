#ifndef _FONT_STRUCT_H__
#define _FONT_STRUCT_H__

#include "PortGUI.h"

#define FONT_TYPE_MONO    1
#define FONT_TYPE_AA2     2
#define FONT_TYPE_AA4     4
#define FONT_TYPE_VH      8

typedef struct GUIChar_Info
{
   GUI_CONST U8 GUI_PTR *pData;                                  
	 U8 Len;                                                       
	 S16 Xoffset;        /* for characters with variable height. */
	 S16 Xadvance;                                                 
	 U16 Code;           /* 0xD8, 0xD822, ...                    */ 
	 S16 Yoffset;
	 U8 Height;
}GUIChar_Info;

typedef struct GUIChar_Prop
{
   GUI_CONST U8 GUI_PTR *pData;                                  
	 U8 Len;                                                       
	 S16 Xoffset;        /* for characters with variable height. */
	 S16 Xadvance;                                                 
	 U16 Code;           /* 0xD8, 0xD822, ...                    */ 
}GUIChar_Prop;

typedef struct GUIChar_PropVH
{
   GUI_CONST GUIChar_Prop GUI_PTR *Info;
   S16 Yoffset;
   U8 Height;
}GUIChar_PropVH;

//union aa{int a; float b;};

typedef struct GUIFont_Prop 
{
  U8 FontType;          /* FONT_MONO, FONT_AA2, FONT_AA4 */
  union {               /* because of if other type of font different. */
    GUI_CONST void GUI_PTR **ppFontChar;
    GUI_CONST GUIChar_PropVH GUI_PTR *ppFontCharsVH;   
    GUI_CONST GUIChar_Prop GUI_PTR **ppFontChars;
   }pp;
	//GUIChar_Prop pp ;
  U16 NumChars;         /* number of chars exist in font. */
  U8 Height;
  U8 Base;
  F32 XMag;              /* Magnification x */
  F32 YMag;              /* Magnification y */
}GUIFont_Prop;


typedef U32 GUI_GetPixelLen(GUI_CONST GUIFont_Prop GUI_PTR *pFont, GUI_CONST char GUI_PTR *str, U16 Len);
typedef struct FontApi{
	 GUI_GetPixelLen *pfGetTextLen;
}FontApi;


#endif
