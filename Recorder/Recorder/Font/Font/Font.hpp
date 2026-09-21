#ifndef __FONT_H_
#define __FONT_H_

#include "FontStruct.h"
#include "PortGUI.h"
#include "GUIMBitmap.h"

/*
  98/02/08
  Input character coding from editor is UTF-8.
  in font class convert UTF-8 to Unicode and
  also coding in font file is Unicode.
  therefore always at the GUI platform
  UTF-8 convert to Unicode.
*/

#define GUI_TEXTALIGN_HORIZONTAL  GUI_ALIGN_HORIZONTAL //(0x3)
#define GUI_TEXTALIGN_LEFT        GUI_ALIGN_LEFT       //(0x0)
#define GUI_TEXTALIGN_RIGHT       GUI_ALIGN_RIGHT	    //(0x1)
#define GUI_TEXTALIGN_HCENTER     GUI_ALIGN_HCENTER	  //(0x2)
                                
#define GUI_TEXTALIGN_VERTICAL    GUI_ALIGN_VERTICAL   //(0x3<<2)
#define GUI_TEXTALIGN_TOP         GUI_ALIGN_TOP	      //(0x0)
#define GUI_TEXTALIGN_BOTTOM      GUI_ALIGN_BOTTOM	    //(0x1<<2)
#define GUI_TEXTALIGN_VCENTER     GUI_ALIGN_VCENTER    //(0x1<<3)

#define GUI_TEXTALIGN_CENTER      GUI_ALIGN_CENTER    

#define GUI_FONT_DIR_RTL          (0)
#define GUI_FONT_DIR_LTR          (1)
                                 
//#define GUI_FONT_MASK_WRAP       (0x7)
#define GUI_FONT_NONE_WRAP        0x1  /*(1<<0)*/
#define GUI_FONT_CHAR_WRAP        0x2  /*(1<<1)*/
#define GUI_FONT_WORD_WRAP        0x4  /*(1<<2)*/
#define GUI_FONT_TRANSPARENT      GUI_BITMAP_TRANSPARENT /*(1<<3)*/
#define GUI_FONT_REVERSE          GUI_BITMAP_REVERSE     /*(1<<4)*/
#define GUI_FONT_ROTATION         GUI_BITMAP_ROTATION    /*(1<<6)*/
/* bit 7 is reserve for RTL. */

#define GUI_MAX_LEN_TXT           0xFFFFFFFF

extern "C" {
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontVazirmatn_Medium48;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontDubai_Light47;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontDubai_Light58;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontDubai_Light42;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontVazirmatn_Thin51;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontVazirmatn_Thin78;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontVazirmatn_ExtraLight43;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontVazirmatn_ExtraLightItalic43;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontVazirmatn_Thin45;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontVazirmatn_Thin24;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontVazirmatn_Light60;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontVazirmatn_Light48;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontVazirmatn_Thin60;
//extern GUI_CONST GUIFont_Prop GUI_VH_UCFontVazirmatn_Thin48;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontAA4Vazirmatn_Thin60;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontAA4Tahoma50;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontAA4B_Titr60;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontAA4Arial70;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontTahoma30;
extern GUI_CONST GUIFont_Prop GUI_FH_UCFontB_Roya40;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontTahoma14;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontAA4persian_sols_234;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontAA4ZARGHAN_MOALA50;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontAA4ZARGHAN_MOALA75;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontAA4persian_sols_280;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontAA4B_Koodak40;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontAA4B_Titr34;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontAA4Tahoma30;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontAA4IranNastaliq42;

extern GUI_CONST GUIFont_Prop GUI_VH_UCFontAA4Arial85;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontAA4Arial75;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontAA4Arial55;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontAA4Arial50;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontAA4Arial44;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontAA4Arial40;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontAA4Arial35;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontAA4Arial34;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontAA4Arial30;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontAA4Arial30;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontAA4Arial25;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontAA4Arial24;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontAA4Arial19;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontAA4Arial15;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontAA4Arial12;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontAA4National_Park_Outline55;
extern GUI_CONST GUIFont_Prop GUI_VH_UCFontAA4Symbols180;

};
#define DEFAULT_FONT          GUI_VH_UCFontTahoma14//GUI_VH_UCFontAA4Tahoma30
/*******************************************************************************
********************************************************************************
                        FONT CLASS
********************************************************************************
*******************************************************************************/
class Font: public MBitmap
   {
         public:
              friend class WidgetFont;

              Font(void);
              Font(GUI_CONST GUIFont_Prop GUI_PTR *_pFont);
              U8   SetFont(GUI_CONST GUIFont_Prop GUI_PTR *_pFont);
              void SetDirection(U8);
              U8   GetDirection(void);
              //void _PutCharAA4_PE(U16 c);
				      
              //void PutCharPersian(U16 c);
              //void PutsPersian(GUI_CONST char GUI_PTR *str);
              //void PutsInRect(GUI_CONST char GUI_PTR *str, U16 Len);//, GUI_Rect &r);
              void PutsWrap(GUI_CONST char GUI_PTR *str,  GUI_CONST GUI_Rect &r) ;
              U32  StrLen2Byte(GUI_CONST char GUI_PTR *str, U32 Len);
              U32  StrLen2Char(GUI_CONST char GUI_PTR *str, U32 Len);
              U8   GetCharNumByte(U16 c);
              
              void SetProperty(U8 bitNum);
              void ClearProperty(U8 bitNum);
              U8   IsWordWrap(void);
              U8   IsCharWrap(void);
              U8   IsReverse(void);
              U8   IsTransparent(void);
              U8   IsRotation(void);
              U8   GetWrapMode(void);
              
              void PutsMaxLen(GUI_CONST char GUI_PTR *str, U32 Len=GUI_MAX_LEN_TXT);
              
              //U32 GetLenText(GUI_CONST char GUI_PTR *str, U32 NumChar);
              U8  GetCharPixelSize(U16 c);
              U32 GetTxtPixelSize(GUI_CONST char GUI_PTR *str, U32 NumChar=GUI_MAX_LEN_TXT);
              
              void SetTextColor(GUI_TYPE_COLOR);
              void SetTextBgColor(GUI_TYPE_COLOR);
              
              GUI_TYPE_COLOR  GetTextColor(void);
              GUI_TYPE_COLOR  GetBgTextColor(void);
              U8   GetFontHeight(void);
              U8   GetCharHeight(U16 c);
              GUI_TYPE_X  GetCursorX(void);
              GUI_TYPE_Y  GetCursorY(void);

              U32  GetNumLines(GUI_CONST char GUI_PTR *str, U16 Len);
              U32  GetNumLines(GUI_CONST char GUI_PTR *str);
              U32  GetNumCharsInLine(GUI_CONST char GUI_PTR *str, U16 Len);
              U32  GetNumCharsInRect(GUI_CONST char GUI_PTR *str, GUI_CONST GUI_Rect &r);

              void TextAlign(GUI_CONST char GUI_PTR *str, GUI_Rect *r, U8 Align);
              void PutTextInRect(GUI_CONST char GUI_PTR *str, /*GUI_CONST */GUI_Rect r, U8 Align);

              
       protected:  //ghesmathaei ke nabayad tavasote sheye 'Font' dar widget ha tavasote karbar nahaei dar dastre bashand amma khode widget ha(code dakhele class) az tarighe class 'WidgetFont' bayad be anha dastresi dashteh bashand.
              void SetCursorX(GUI_TYPE_X x);
              void SetCursorY(GUI_TYPE_Y y);
              void SetCursor(GUI_TYPE_X x, GUI_TYPE_Y y); 

              void PutTextInLine(GUI_CONST char GUI_PTR *str, GUI_Rect r, U8 Align);
              void PutChar(U16 c);

       private:
              //Bitmap CharBmap;
              void _PutRTLText(GUI_CONST char GUI_PTR *str, U32 Len);
              void _PutLTRText(GUI_CONST char GUI_PTR *str, U32 Len);
              S32 _BSearch(GUI_CONST GUIChar_Prop GUI_PTR *st[], U16 len, U16 c);
              S32 _BSearch(GUI_CONST GUIChar_PropVH GUI_PTR *st, U16 len, U16 c);
              
              S16 _GetYoffset(U16 c);
//            void _PutsLenAndSetCursor(GUI_CONST char GUI_PTR *str, U32 Len, GUI_Rect *r);
              void PutsCharWrap(GUI_CONST char GUI_PTR *str);
              void PutsWordWrap(GUI_CONST char GUI_PTR *str, GUI_Rect &r);
              U32  _NumWordWrap(GUI_CONST char GUI_PTR *str, U16 maxLenPixel);//, U32 *lenPixel);
              U32  _NumCharWrap(GUI_CONST char GUI_PTR *str, U16 maxLenPixel);//, U32 *lenPixel);
              U16  _FindFirstChar(GUI_CONST char GUI_PTR *str, U32 Len, U16 c);
              S32  _FindFirstChar1(GUI_CONST char GUI_PTR *str, U8 c);
              U16  _UCGetCharIncStr(GUI_CONST char GUI_PTR **str);
              U8   _EndOfLine(GUI_CONST char GUI_PTR **str);
              
              GUI_CONST U8* GetCharData(U16 Char);
              GUI_CONST GUIChar_Prop GUI_PTR* FindChar(U16 c);

              union{
                    GUI_CONST GUIFont_Prop *pFont;
              };
              GUI_TYPE_X 	cursorX;		/* x position */
              GUI_TYPE_Y 	cursorY;		/* y position */
	 };


#endif
   
	  
