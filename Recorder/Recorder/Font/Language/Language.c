#include "Language.h"
#include "PersianLang.h"
#include "LatinLang.h"
#include "Unicode.h"
#include "FontStruct.h"
//#include "debug.h"
//#include "PublicFont.h"

/*************************************************************************
* return length of string to Byte.
* Len is to character
* Exm: "محمد" is 8 byte.
*************************************************************************/
static U16 _StrLen2Byte(GUI_CONST char GUI_PTR *str, U16 Len)
{
	U16 i=0;
	U16 numByte = 0;
	
  for(i=0; (*str) && (Len>0) ; Len--)
	{
	   i = Unicode_GetCharNumByte(*str);
		 str += i;
		 numByte += i;
  }
	
	return numByte;
}

/*************************************************************************
* Detect language from Unicode encoded text.
*************************************************************************/
static U16 _DetectLang(U16 c)
{

    if((c>=0x20 && c<0x2F) || (c>=0x3A && c<=0x3F)|| (c>=0x7B && c<=0x80))     //modify in 1402-011-24
    {
        return LANGUAGE_NUM_SYMBOL;
    }

    if((c>=0x6F0 && c<=0x6F9) || (c>=0x30 && c<=0x39) || c>=0x41 && c<=0x7A)           //modify in 1402-011-24 //0x6F0-0x6F9 is '0' to '9' in persian shape //0x30-0x39 is '0' to '9'
    {
        return LANGUAGE_BASIC_LAYIN;
    }

    if(c>=0x400 && c<=0x52F) //1402-09-06 => CYRILLIC (russian)
    {
        return LANGUAGE_BASIC_LAYIN;
    }

    if (c >= 0x3300 && c <= 0x9FFF) //1402-09-06 => china (CJK)
    {
        return LANGUAGE_BASIC_LAYIN;
    }

    if(IsPerArabic(c) == LANGUAGE_PERSIAN_ARABIC)
    {
        return LANGUAGE_PERSIAN_ARABIC;
    }
    return LANGUAGE_NUM_SYMBOL;         /*98-08-23*/
        //return LANGUAGE_UNKNOWN;            //invalid language.
}

/*************************************************************************
* Ignor unknown character.
*************************************************************************/
static U8 IgnorChar(GUI_CONST char GUI_PTR **str)
{
  if((**str)>0 && (**str)<32)
  {
     (*str)++;
      return __TRUE_;
  }
  
  return __FALSE_;
}

/*************************************************************************
* Split text according to different language.
* Note: Unknown characters within the text should not exist.
* Unknown character is a character that is not exist in supported languages.
* \return number of character in the splited text.
*************************************************************************/
static U16 _SplitText2Lang(/*GUI_CONST GUIFont_Prop GUI_PTR *pFont,*/ U8 *pLang, GUI_CONST char GUI_PTR *str, U16 Len)
{
	U8  Language  = 0;
	U16 numChar     = 0;
	//GUI_CONST char GUI_PTR *pTxt = str;
	
	if((__NULL_ == str) || (__NULL_ == *str) || (__NULL_ == pLang) /*|| (__NULL_ == pFont)*/ || (0 == Len))
	{
		 return 0;
  }
	
	//while(*str)
	//{
	    (*pLang) = _DetectLang(Unicode_GetChar(str));                   /* Find Number of character in a language. */
	    if(LANGUAGE_UNKNOWN == (*pLang))
	    {
	    	 return 0;                                                   /* symbols*/ /* replace character with ?.*//* There unsupported characters in the text. */
         GUI_DBG("Not supported character.");
	    	 //debug("Not supported character.");
      }
			
	    str+=Unicode_GetCharNumByte(*str);                           /* count increment to 1 */
	    for(Len--, numChar=1; (*str) && (0 != Len) ; str+=Unicode_GetCharNumByte(*str), Len--)        /* Len--: because of befor for one character used. */
	    {
         IgnorChar(&str);
				 Language = _DetectLang(Unicode_GetChar(str));
	    	 if((*pLang == Language) || (Language == LANGUAGE_NUM_SYMBOL))
	    	 {
	    		  numChar++;
         }
	    	 else
	    	 {
	    		  break;
         }
      }
			
      //str = pTxt;
	//}
	
	//*str = pTxt;
	return numChar;
}

/*************************************************************************
* return pixel of size a text in special language.
*
*************************************************************************/
static U32 _GetPixelSizeTxt(GUI_CONST GUIFont_Prop GUI_PTR *pFont, GUI_CONST char GUI_PTR *str, U8 Lang, U16 Len)
{
	U32 pixelSize = 0;
	if((__NULL_ == str) || (__NULL_ == *str) || (__NULL_ == pFont) || (0 == Len))
	{
		 return 0;
  }
	
	switch(Lang)
	{
		 case 0: return 0;                                   /* symbols*/ /* replace character with ?.*//* There unsupported characters in the text. */
		 case LANGUAGE_PERSIAN_ARABIC: pixelSize += PixlSizeTxtPE(pFont, str, Len); break;
		 case LANGUAGE_NUM_SYMBOL    :
		 case LANGUAGE_BASIC_LAYIN   : pixelSize += PixlSizeTxtEN(pFont, str, Len); break;
	}
	
	return (pixelSize * pFont->XMag);
}

/*************************************************************************
* Find a char in font and return information.
* Length of string is to character no to byte.
*************************************************************************/
U32 GUI_GetPixelSizeText(GUI_CONST GUIFont_Prop GUI_PTR *pFont, GUI_CONST char GUI_PTR *str, U16 Len)
{
	U8  Language  = 0;
	U16 numChar   = 0;
	U32 pixelSize = 0;
	//GUI_CONST char GUI_PTR *pTxt = str;
	
	if((__NULL_ == str) || (__NULL_ == *str) || (__NULL_ == pFont) || (0 == Len))
	{
		 return 0;
  }
	
	while((*str) && (0 != Len))
	{
      numChar = _SplitText2Lang(/*pFont,*/ &Language, str, Len);
		  if(0 == numChar)
			{
				 return pixelSize;//0;           //94.06.26
      }
			pixelSize += _GetPixelSizeTxt(pFont, str, Language, numChar);
//	    switch(Language)
//	    {
//	    	 case 0: return 0;                                   /* replace character with ?.*//* There unsupported characters in the text. */
//				 case LANGUAGE_PERSIAN_ARABIC: pixelSize += PixlSizeTxtPE(pFont, str, numChar); break;
//	    	 case LANGUAGE_BASIC_LAYIN   : pixelSize += PixlSizeTxtEN(pFont, str, numChar); break;
//      }
      //str = pTxt;
			str += _StrLen2Byte(str, numChar);
			Len -= numChar;
	}
	
	return pixelSize;
}

/*************************************************************************
* return Correct form of the character according to position of character.
* In languages such as Arabic and its derivatives with respect to its-
* -position of each character can have a different form.
*
* \parameter CharPos: character position start of zero(to character, no byte).
*                         
*************************************************************************/
U16 GUI_GetCharInCurPos(GUI_CONST GUIFont_Prop GUI_PTR *pFont, GUI_CONST char GUI_PTR **str, U16 charPos)
{
	U8  Language  = 0;
	U16 numByte   = 0;
	U32 PixelSize = 0;
	U16 c=0;
	GUI_CONST char GUI_PTR *pTxt = *str;
	
	if((__NULL_ == str) || (__NULL_ == *str) || (__NULL_ == **str) || (__NULL_ == pFont))
	{
		 return 0;
  }
	
	c = Unicode_GetChar(pTxt);
	if( 0 == (numByte = Unicode_GetCharNumByte(*pTxt)))   //94.09.12
  {
      return 0;
  }

  if((__LF_ == c) || (__CR_ == c))
  {
     goto Lable;
  }
  
  Language = _DetectLang(c);
	switch(Language)
	{
    
		case 0: pTxt += numByte;                          /* for ignore not exist character. */
		        *str = pTxt;
			      return 1;                                 /* replace character with ?.*/ /* There unsupported characters in the text. */
			    
		case LANGUAGE_PERSIAN_ARABIC: 
			    if(charPos == 0)
					{
						 c = EncodePE(pTxt, 1);
          }
					else
					{
						 c = EncodePE(pTxt, 0);
          }
					break;
								
		 case LANGUAGE_BASIC_LAYIN:
					break;
  }
	
  Lable:
	pTxt += numByte;
	*str = pTxt;//str = &pTxt;
	return c;
}

/*************************************************************************
* Private.
*                         
*************************************************************************/
U32 GUI_GetCharCursorPos(GUI_CONST GUIFont_Prop GUI_PTR *pFont, GUI_CONST char GUI_PTR *str, U16 Len, U8 *GUI_CONST pIsRTL)
{
	U16 numChar   = 0;
	U8  Language  = 0;
	
	if((__NULL_ == str) || (__NULL_ == *str) || (__NULL_ == pFont) || (__NULL_ == pIsRTL) || (0 == Len))
	{
		 return 0;
  }
	
  numChar = _SplitText2Lang(&Language, str, Len);
	switch(Language)
	{
		 case 0: return 0;                                   /* symbols*/ /* replace character with ?.*//* There unsupported characters in the text. */
		 case LANGUAGE_PERSIAN_ARABIC: *pIsRTL = 1; break;
		 case LANGUAGE_BASIC_LAYIN   : *pIsRTL = 0; break;
		 case LANGUAGE_NUM_SYMBOL    :  break;
	}
  	
	return _GetPixelSizeTxt(pFont, str, Language, numChar);
}

