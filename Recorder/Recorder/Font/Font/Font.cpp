#include "Font.hpp"
#include "Unicode.h"
#include "Language.h"   

#define GUI_FONT_LTR      (1<<7)
#define GUI_FONT_RTL      (~(1<<7))

//#define GUI_FONT_STATUS_MASK (GUI_FONT_NONE_WRAP || GUI_FONT_CHAR_WRAP || GUI_FONT_WORD_WRAP)    /* All status font otherwise status of bitmap class. */
#define GUI_FONT_WRAP_MASK (GUI_FONT_NONE_WRAP | GUI_FONT_CHAR_WRAP | GUI_FONT_WORD_WRAP)

#define FONT_DEBUG        0

/*************************************************************************
* Constructor function for initialization public or private variable.
* 
*************************************************************************/
Font::Font()
{
    SetFont((GUI_CONST GUIFont_Prop*)(&DEFAULT_FONT));
    cursorX = 0;					/* x position */
    cursorY = 0;					/* y position */
    Status  = GUI_FONT_LTR;
    SetProperty(GUI_FONT_CHAR_WRAP);
}

/*************************************************************************
* Constructor function for initialization public or private variable.
* 
*************************************************************************/
Font::Font(GUI_CONST GUIFont_Prop GUI_PTR *_pFont)
{
    Font();
    SetFont(_pFont);
}

/*************************************************************************
* Set or Change Font.
*
*************************************************************************/
U8 Font::SetFont(GUI_CONST GUIFont_Prop GUI_PTR *_pFont)
{
    if(__NULL_ == _pFont)
    {
        pFont = __NULL_;
        return __FALSE_;
    }

    pFont = _pFont;
    return __TRUE_;
}

/*************************************************************************
* Set direction write text.
*
*************************************************************************/
void Font::SetDirection(U8 dir)
{
    if(dir == GUI_FONT_DIR_LTR )
    {
        Status |= GUI_FONT_LTR;
    }
    else if(dir == GUI_FONT_DIR_RTL)
    {
        Status &= GUI_FONT_RTL;
    }
}

/*************************************************************************
* Get direction write text.
*
*************************************************************************/
U8 Font::GetDirection()
{
    if((Status & GUI_FONT_LTR) == 0)
    {
        return GUI_FONT_DIR_RTL;
    }
    return GUI_FONT_DIR_LTR;
}

/*************************************************************************
* Set status bit
*************************************************************************/
void Font::SetProperty(U8 bitNum)
{
    if(bitNum & GUI_FONT_WRAP_MASK)
    {
        ClearProperty(GUI_FONT_NONE_WRAP | GUI_FONT_CHAR_WRAP | GUI_FONT_WORD_WRAP);
    }

    Bitmap::SetProperty(bitNum);
}

/*************************************************************************
* Clear status bit
*************************************************************************/
void Font::ClearProperty(U8 bitNum)
{
    Bitmap::ClearProperty(bitNum);
}

/*************************************************************************
* Is word wrap?
*************************************************************************/
U8 Font::IsWordWrap()
{
    return ((Status & GUI_FONT_WORD_WRAP) ? __TRUE_ : __FALSE_);
}

/*************************************************************************
* Is Char wrap?
*************************************************************************/
U8 Font::IsCharWrap()
{
    return ((Status & GUI_FONT_CHAR_WRAP) ? __TRUE_ : __FALSE_);
}

/*************************************************************************
* Is word wrap?
*************************************************************************/
U8 Font::GetWrapMode()
{
    return (Status & (GUI_FONT_CHAR_WRAP | GUI_FONT_NONE_WRAP | GUI_FONT_WORD_WRAP));
}

/*************************************************************************
* 
*
*************************************************************************/
U8 Font::GetFontHeight()
{
    return (pFont->Height);// * pFont->YMag);//FontYScale;
}

/*************************************************************************
* put string into a rectangle.
*
*************************************************************************/
//void Font::PutsInRect(GUI_CONST char GUI_PTR *str, U16 Len/*, GUI_Rect &r*/)
//{	
//	
//}

/*************************************************************************
* get char from str & move str to next character.
*
*************************************************************************/
U16 Font::_UCGetCharIncStr(GUI_CONST char GUI_PTR **str)
{
    U16 c =0;
    if((__NULL_ == str) && (__NULL_ == *str) && (__NULL_ == **str))
    {
        return 0;
    }

    c = Unicode_GetChar(*str);
    *str += Unicode_GetCharNumByte(**str);

    return c;
}

/*************************************************************************
*
*************************************************************************/
/*void Font::PutCharPersian(U16 c)
{

}*/

    /*************************************************************************
* calculate number of charcater in the 'maxLenPixel'.
* lenPixel: length of str in one line to pixel.
*************************************************************************/
U32 Font::_NumWordWrap(GUI_CONST char GUI_PTR *str, U16 maxLenPixel)//, U32 *lenPixel)
{
    U32 lenWord      = 0;
    U32 lenWord1      = 0;
    U32 wordPixlSize = 0;
    U32 txtPixlSize  = 0;
    U32 numChar      = 0;

    if((__NULL_ == str) || (__NULL_ == *str))// || (__NULL_ == lenPixel))
    {
        return 0;
    }

    while(*str && __LF_ != *str)
    {
        lenWord = _FindFirstChar1(str, ' ');
        if(0 == lenWord)                                              /* Not Found */
        {
            lenWord = StrLen2Char(str, GUI_MAX_LEN_TXT/*0*/);              /* for last word of sentence. */
            if(0 == lenWord)                                           /* Not Found */
            {
                return 0;                                               /* Must be not occur. */
            }
        }
        lenWord1 = _FindFirstChar1(str, __LF_);
        if((lenWord1 < lenWord) && (0 != lenWord1))
        {
            lenWord = lenWord1-1;                                      /* -1: for not computation LF */
        }

        wordPixlSize = GUI_GetPixelSizeText(pFont, str, lenWord);     /* get length of a word to pixel. */
        if((txtPixlSize + wordPixlSize) > maxLenPixel)
        {
            if(0 == numChar)
            {
                /* call charWrap. */
                return _NumCharWrap(str, maxLenPixel);//, lenPixel);
            }
            //*lenPixel = txtPixlSize;
            return numChar;
        }
        numChar += lenWord;
        txtPixlSize += wordPixlSize;
        str += StrLen2Byte(str, lenWord);                             /* go to next word. */
    }

    //*lenPixel = txtPixlSize;
    return numChar;
}


/*************************************************************************
* calculate number of charcater in the 'maxLenPixel'.
* lenPixel: length of str in one line to pixel.
*************************************************************************/
U32 Font::_NumCharWrap(GUI_CONST char GUI_PTR *str, U16 maxLenPixel)//, U32 *lenPixel)
{
    U8 charPixlSize  = 0;
    U16 txtPixlSize  = 0;
    U16 numChar      = 0;
    U16 c = 0;

    if((__NULL_ == str) || (__NULL_ == *str))
    {
        return 0;
    }

    for(U16 i=0; (*str) ; i++)
    {
        c = GUI_GetCharInCurPos(pFont, &str, i);                       /* get Unicode character & go to next character. */
        if((__LF_ == c) || (__CR_ == c) || (0 == c))
        {
            return numChar;
        }
        charPixlSize = GetCharPixelSize(c);
        if((txtPixlSize + charPixlSize) > maxLenPixel)
        {
            //   if(0 == numChar)
            //   	{
            //      return 0;                                                /* MaxLenPixel lower than even a character. */
            //   	}
            //*lenPixel = txtPixlSize;
            return numChar;
        }
        numChar ++;
        txtPixlSize += charPixlSize;
    }

    //*lenPixel = txtPixlSize;
    return numChar;
}

/*************************************************************************
* puts string with wrap mode.
*************************************************************************/
void Font::PutsWrap(GUI_CONST char GUI_PTR *str, GUI_CONST GUI_Rect &r)
{
    U32 NumChars1Line = 0;
    U8 Dir = GetDirection();

#if(FONT_DEBUG)
    LCDApi_PutRect1(r.x0, r.y0, r.x1, r.y1,1);
#endif
    cursorY = r.y0;
    while((__NULL_ != *str) && (r.y1 > cursorY))
    {
        cursorX = (Dir == GUI_FONT_DIR_RTL) ? r.x1 : r.x0;
        NumChars1Line = GetNumCharsInLine(str, (r.x1-r.x0));

        PutsMaxLen(str, NumChars1Line);
        str += StrLen2Byte(str, NumChars1Line);
        _EndOfLine(&str);
        if(__NULL_ != (*str))
        {
            cursorY += (GetFontHeight() * pFont->YMag);
        }
    }
}

/*************************************************************************
* put string string with char wrap mode.
*************************************************************************/
void Font::PutsCharWrap(GUI_CONST char GUI_PTR *str)
{

}

/*************************************************************************
* 
*************************************************************************/
void Font::PutsMaxLen(GUI_CONST char GUI_PTR *str, U32 Len)
{
    if((__NULL_ == str) || (__NULL_ == *str) || (0 == Len))
    {
        return;
    }

    if(GetDirection() == GUI_FONT_DIR_RTL)
    {
        _PutRTLText(str, Len);
    }
    else
    {
        _PutLTRText(str, Len);
    }

}

/*************************************************************************
* write txet from right to left screen.
*************************************************************************/
void Font::_PutRTLText(GUI_CONST char GUI_PTR *str, U32 Len)
{
    U16 c = 0;
    S32 pixelSize = 0;
    U32 backPixelSize = 0;
    U8 IsRTL = 0;
    U8 lenPixlChar = 0;

    if((__NULL_ == str) || (__NULL_ == *str) || (0 == Len))
    {
        return;
    }

    for(U16 i=0; (*str) && (Len>0); /*i++, Len--*/)
    {
        pixelSize = (S32)GUI_GetCharCursorPos(pFont, str, Len, &IsRTL);
        if(0 != pixelSize)                    /* for when character not exist in the font. */
        {
            if(IsRTL == 1)
            {
                for(/*i++*/; (pixelSize>0) && (*str) && (Len>0); i++, Len--)
                {
                    c = GUI_GetCharInCurPos(pFont, &str, i);
                    lenPixlChar = GetCharPixelSize(c);
                    cursorX   -= lenPixlChar;
                    pixelSize -= lenPixlChar;
                    PutChar(c);
                }
            }
            else
            {
                cursorX -= pixelSize;
                backPixelSize = (U32)pixelSize;
                for(/*i++*/; (pixelSize>0) && (*str) && (Len>0); i++, Len--)
                {
                    c = GUI_GetCharInCurPos(pFont, &str, i);
                    lenPixlChar = GetCharPixelSize(c);
                    PutChar(c);
                    cursorX   += lenPixlChar;
                    pixelSize -= lenPixlChar;

                }
                cursorX -= backPixelSize;
            }
        }
        else
        {
            GUI_GetCharInCurPos(pFont, &str, i);
            Len--;
            i++;
        }
    }
}

/*************************************************************************
* write txet from left to right screen.
*************************************************************************/
void Font::_PutLTRText(GUI_CONST char GUI_PTR *str, U32 Len)
{
    U16 c = 0;
    S32 pixelSize = 0;
    U32 backPixelSize = 0;
    U8 IsRTL = 0;
    U8 lenPixlChar = 0;

    if((__NULL_ == str) || (__NULL_ == *str) || (0 == Len))
    {
        return;
    }

    for(U16 i=0; (*str) && (Len>0); )
    {
        pixelSize = (S32)GUI_GetCharCursorPos(pFont, str, Len, &IsRTL);
        if(0 != pixelSize)                    /* for when character not exist in the font. */
        {
            if(IsRTL == 0)
            {
                for(/*i++*/; (pixelSize>0) && (*str) && (Len>0); i++, Len--)
                {
                    c = GUI_GetCharInCurPos(pFont, &str, i);
                    lenPixlChar = GetCharPixelSize(c);
                    PutChar(c);
                    cursorX   += lenPixlChar;
                    pixelSize -= lenPixlChar;
                }
            }
            else     /* Arabic */
            {
                cursorX += pixelSize;
                backPixelSize = (U32)pixelSize;
                for(/*i++*/; (pixelSize>0) && (*str) && (Len>0); i++, Len--)
                {
                    c = GUI_GetCharInCurPos(pFont, &str, i);
                    lenPixlChar = GetCharPixelSize(c);
                    cursorX   -= lenPixlChar;
                    pixelSize -= lenPixlChar;
                    PutChar(c);

                }
                cursorX += backPixelSize;
            }
        }
        else
        {
            GUI_GetCharInCurPos(pFont, &str, i);
            Len--;
            i++;
        }
    }
}

/*************************************************************************
* length of string to character.
* if len == 0 means  of all string.
* Exm: "محمد" is 4 character.
*************************************************************************/
U32 Font::StrLen2Char(GUI_CONST char GUI_PTR *str, U32 Len)
{
    U16 i=0;

    /*if(0 == Len)
	{
		Len = 0xFFFF;
  }*/
    for(i=0; (*str) && (Len>0) ; i++, Len--)
    {
        _UCGetCharIncStr(&str);
    }

    return i;
}

/*************************************************************************
* return length of character to Byte.
* Exm: "م" is 2 byte.
* 94.07.17 added.
*************************************************************************/
U8 Font::GetCharNumByte(U16 c)
{
    return Unicode_GetCharNumByte(c);
}

/*************************************************************************
* return length of string to Byte.
* Len is to character
* Exm: "محمد" is 8 byte.
* for calculate all of string use from: StrLen2Byte(str, MAX_LEN_TXT)
*************************************************************************/
U32 Font::StrLen2Byte(GUI_CONST char GUI_PTR *str, U32 Len)
{
    U16 i=0;
    U16 numByte = 0;

    /*if(0 == Len)
	{
		Len = 0xFFFF;
  }*/
    for(i=0; (*str) && (Len>0) ; Len--)
    {
        i = Unicode_GetCharNumByte(*str);
        str += i;
        numByte += i;
    }

    return numByte;
}

/*************************************************************************
* Find first 'c' character in the string and return  of string befor
* it.
* Length of string is to character. 
* Exm: "hello world!" , c== ' ' => return 6;
* Exm  " hello world" , c== ' ' => return 1;
*************************************************************************/
U16 Font::_FindFirstChar(GUI_CONST char GUI_PTR *str, U32 Len, U16 c)
{
    //U16 Char=0;
    if((__NULL_ == str) || (__NULL_ == *str) || (0 == Len))
    {
        return 0;
    }

    for(U32 i=1; (i<=Len) && (*str); i++)                  /* i start from 1 because of return  of string befor 'c' */
    {
        if(_UCGetCharIncStr(&str) == c)
        {
            return i;
        }
    }

    return 0;
}

/*************************************************************************
* Find first index of 'c' character in the string.
*
*************************************************************************/
S32 Font::_FindFirstChar1(GUI_CONST char GUI_PTR *str, U8 c)
{
    return _FindFirstChar(str, /*StrLen2Char(str, MAX_LEN_TXT)*/GUI_MAX_LEN_TXT, c);
}

/*************************************************************************
* @berif Calculate length of string from zer ofsset to NamChar offset.
*        (str[0] to str[NumChar])
*
*************************************************************************/
U8 Font::GetCharPixelSize(U16 c)
{
    GUI_CONST GUIChar_Prop GUI_PTR *pChar = FindChar(c);
    return (__NULL_ != pChar) ? (/*pChar->Len*/pChar->Xadvance * pFont->XMag) : 0;
}


/*************************************************************************
* @berif Calculate length of string from zer ofsset to NamChar offset.
*        (str[0] to str[NumChar])
*
* for calculate all of text use from: GetTxtPixelSize(str, MAX_LEN_TXT)
*************************************************************************/
U32 Font::GetTxtPixelSize(GUI_CONST char GUI_PTR *str, U32 NumChar)
{
    return GUI_GetPixelSizeText(pFont, str, NumChar);
}

/*************************************************************************
*
*************************************************************************/
/*void Font::PutsPersian(GUI_CONST char GUI_PTR *str)
{
	#if 0
	if((__NULL_ == str) || (__NULL_ == *str))
	{
		 return;
  }

PutCharPersian(EncodePE(str, 1));             //first character of persian font.
str += Unicode_GetCharNumByte(*str);
while(*str)
{
    PutCharPersian(EncodePE(str, 0)); //pfSetPixel(PEmap[curnLet-0x621][stat]); //(PEmap[curnLet-0x621][0]+stat);
    str += Unicode_GetCharNumByte(*str);
}
#endif
}*/

    /*************************************************************************
*
*************************************************************************/
void Font::TextAlign(GUI_CONST char GUI_PTR *str, GUI_Rect *r, U8 Align)
{
    S32 TxtAlign = 0;
    GUI_TYPE_X *px = __NULL_;
    U8 Dir = GetDirection();
    GUI_TYPE_X Len = (r->x1 - r->x0);

    if(__NULL_ == r)
    {
        return;
    }

    switch(Align & GUI_TEXTALIGN_VERTICAL)
    {
    case GUI_TEXTALIGN_BOTTOM :
    case GUI_TEXTALIGN_VCENTER:
        TxtAlign = ((r->y1 - r->y0) - ((pFont->Height * pFont->YMag ) * GetNumLines(str, Len)));
        if(TxtAlign <= 0)
        {
            TxtAlign = 0;
            break;
        }
        r->y0 += TxtAlign;
        if(Align & GUI_TEXTALIGN_VCENTER)
        {
            r->y0 -= (TxtAlign/2);
        }
        r->y1 = r->y0 + (pFont->Height * pFont->YMag);           //94.09.13
        break;
    }

    px = (Dir == GUI_FONT_DIR_RTL ? &r->x1 : &r->x0);
    switch(Align & GUI_TEXTALIGN_HORIZONTAL)
    {
    /*case GUI_TEXTALIGN_LEFT:
          break;*/
    case GUI_TEXTALIGN_RIGHT  :
    case GUI_TEXTALIGN_HCENTER:
        TxtAlign = (Len - GetTxtPixelSize(str, GetNumCharsInLine(str, Len)));      /* Des001 */
        if(TxtAlign <= 0)
        {
            TxtAlign = 0;
            break;
        }

        *px += (Dir == GUI_FONT_DIR_RTL ? -TxtAlign : TxtAlign);
        if(Align & GUI_TEXTALIGN_HCENTER)
        {
            *px += (Dir == GUI_FONT_DIR_RTL ? (TxtAlign/2) : -(TxtAlign/2));
        }

        px = (Dir == GUI_FONT_DIR_RTL ? &r->x0 : &r->x1);           //94.09.13
        *px = (Dir == GUI_FONT_DIR_RTL ? (r->x1-(Len-TxtAlign)) : (r->x0+(Len-TxtAlign)));              /*TextPixlSize = Len-TxtAlign => ref to Des001*/
        break;
    }

}

/*************************************************************************
* @berif Put text within a specified rectangle.
*
*************************************************************************/
void Font::PutTextInLine(GUI_CONST char GUI_PTR *str, GUI_Rect r, U8 Align)
{
#if(FONT_DEBUG)
    LCDApi_PutRect1(r.x0, r.y0, r.x1, r.y1, 1);
#endif
    TextAlign(str, &r, Align);
    cursorY = r.y0;
    cursorX = (GetDirection() == GUI_FONT_DIR_RTL) ? r.x1 : r.x0;
    PutsMaxLen(str, GetNumCharsInLine(str, (r.x1-r.x0)));//_NumCharWrap(str, (r.x1-r.x0))+1);
}

/*************************************************************************
* @berif Put text within a specified rectangle.
*
*************************************************************************/
U32 Font::GetNumLines(GUI_CONST char GUI_PTR *str, U16 Len)
{
    U8 WrapMode = GetWrapMode();
    U32 numLine = 0;
    U32 numChar = 0;

    while(__NULL_ != *str)
    {
        switch(WrapMode)
        {
        case GUI_FONT_NONE_WRAP:  return 1;
        case GUI_FONT_CHAR_WRAP:  str += (numChar = StrLen2Byte(str, _NumCharWrap(str, Len)));  break;
        case GUI_FONT_WORD_WRAP:  str += (numChar = StrLen2Byte(str, _NumWordWrap(str, Len)));  break;
        default: return 1;
        }
        if((__FALSE_ == _EndOfLine(&str)) && (0 == numChar))     /* if first character no CR or LF and numChar==0. for avoid of inifit loop*/
        {
            return numLine;
        }
        numLine++;
    }

    return numLine;
}

/*************************************************************************
* @berif Get number of line that terminate to '\n'.
*
*************************************************************************/
U32 Font::GetNumLines(GUI_CONST char GUI_PTR *str)
{
    U32 i = 0;
    U16 c = 0;
    U32 numLine=0;

    if((__NULL_ == str) || (__NULL_ == *str))
    {
        return 0;
    }

    for(i=0; __NULL_ != *str; i++)
    {
        c = _UCGetCharIncStr(&str);
        if((__LF_ == c) || (__CR_ == c))
        {
            numLine++;
        }
    }

    return numLine;
}

/*************************************************************************
* @berif Get number of character in the one line.
*
*************************************************************************/
U8 Font::_EndOfLine(GUI_CONST char GUI_PTR **str)
{
    if((__LF_ == **str) || (__CR_ == **str))
    {
        (*str)++;
        return __TRUE_;
    }

    return __FALSE_;
}

/*************************************************************************
* @berif Get number of character in the one line.
*
*************************************************************************/
U32 Font::GetNumCharsInLine(GUI_CONST char GUI_PTR *str, U16 Len)
{
    /* __NULL_ of 'str' controled in the Wrap functions.*/
    switch(GetWrapMode())
    {
    case GUI_FONT_NONE_WRAP:  return _NumCharWrap(str, Len)+1;      /* becuse of one line text existe in the one line.*/
    case GUI_FONT_CHAR_WRAP:  return _NumCharWrap(str, Len);
    case GUI_FONT_WORD_WRAP:  return _NumWordWrap(str, Len);
    default:                  return _NumCharWrap(str, Len)+1;
    }

    return 0;
}

/*************************************************************************
* @berif Get number of character in the a specified rectangle.
*
*************************************************************************/
U32 Font::GetNumCharsInRect(GUI_CONST char GUI_PTR *str, GUI_CONST GUI_Rect &r)
{
    U32 numChar = 0;
    U16 numLine = 1;

    while(__NULL_ != str)
    {
        if((r.y1 - r.y0) > (numLine * (GetFontHeight() * pFont->YMag)))
        {
            return numChar;
        }
        numChar += GetNumCharsInLine(str+numChar, (r.x1 - r.x0));
        //str += numChar;
        numLine++;
    }

    return numChar;
}

/*************************************************************************
* @berif Put text within a specified rectangle.
*
*************************************************************************/
void Font::PutTextInRect(GUI_CONST char GUI_PTR *str, /*GUI_CONST */GUI_Rect r, U8 Align) 
{
    U16 i=0;
    U32 NumChars1Line= 0;
    GUI_Rect ar = {0};              /* Align rectangle. */
    U8 Dir = GetDirection();

#if(FONT_DEBUG)
    LCDApi_PutRect1(r.x0, r.y0, r.x1, r.y1, 1);
#endif

    //cursorY = r.y0;
    while((__NULL_ != *str) && (r.y1 > cursorY))
    {
        ar = r;                                      /* for alignment each line independent of other lines. */ //agar in kar anjam nashavad vaghti khat aval nesbat be x-axis align mishavad roye khotot badi niz tasir migozarad.
        TextAlign(str, &ar, Align);
        cursorX = (Dir == GUI_FONT_DIR_RTL) ? ar.x1 : ar.x0;
        cursorY = ar.y0;

        NumChars1Line = GetNumCharsInLine(str, (ar.x1-ar.x0));
        PutsMaxLen(str, NumChars1Line);
        str += StrLen2Byte(str, NumChars1Line);
        _EndOfLine(&str);
        if(__NULL_ != (*str))
        {
            cursorY += (GetFontHeight() * pFont->YMag);
            r.y0 = cursorY;                            /* for next line alignment. */
        }
    }

}

/*************************************************************************
* Note: Convert to binary searc  h.
*************************************************************************/
GUI_CONST U8 GUI_PTR* Font::GetCharData(U16 c)
{
    //	 for(U32 i=0; (i < pFont->NumChars) && (__NULL_ != pFont->pp.ppFontChars[i]) ; i++)
    //	 {
    //		   if(pFont->pp.ppFontChars[i]->Code == c)
    //			 {
    //				   return pFont->pp.ppFontChars[i]->pData;
    //       }
    //   }

    GUI_CONST GUIChar_Prop GUI_PTR* pCharInfo = FindChar(c);
    return (__NULL_ != pCharInfo) ? pCharInfo->pData : __NULL_;
}

/*************************************************************************
* binary search
*************************************************************************/
S32 Font::_BSearch(GUI_CONST GUIChar_Prop GUI_PTR *st[], U16 len, U16 c)
{
    S32 mid=0, low = 0, high = len - 1;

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
S32 Font::_BSearch(GUI_CONST GUIChar_PropVH GUI_PTR *st, U16 len, U16 c)
{
    U16 mid=0, low = 0;
    S32 high = len - 1;

    if(__NULL_ == st)
    {
        return __NULL_;
    }

    while(((S32)low <= high) && (__NULL_ != st[mid].Info))
    {
        mid = (U16)((S32)low + high) / 2;
        if(c < st[mid].Info->Code)
        {
            high = (S32)mid - 1;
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
GUI_CONST GUIChar_Prop GUI_PTR* Font::FindChar(U16 c)
{
    S32 Find = 0;

    if((pFont->FontType & FONT_TYPE_VH) == FONT_TYPE_VH)
    {
        if((Find = _BSearch(pFont->pp.ppFontCharsVH, pFont->NumChars, c)) != -1)
        {
            return pFont->pp.ppFontCharsVH[Find].Info;
        }
    }
    else            /* for fix height font */
    {
        if((Find = _BSearch(pFont->pp.ppFontChars, pFont->NumChars, c)) != -1)
        {
            return pFont->pp.ppFontChars[Find];
        }
    }

    return __NULL_;                     /* for avoid compiler warning. */
}

/*************************************************************************
* Get Yoffset.
*************************************************************************/
S16 Font::_GetYoffset(U16 c)
{
    S32 Find = 0;

    if((pFont->FontType & FONT_TYPE_VH) == FONT_TYPE_VH)
    {
        if((Find = _BSearch(pFont->pp.ppFontCharsVH, pFont->NumChars, c)) != -1)
        {
            return pFont->pp.ppFontCharsVH[Find].Yoffset;
        }
    }
    else            /* for fix height font */
    {
        return 0;
    }

    return 0;         /* for avoid warning.*/
}

/*************************************************************************
* Get height of char.
*************************************************************************/
U8 Font::GetCharHeight(U16 c)
{
    S32 Find = 0;

    if((pFont->FontType & FONT_TYPE_VH) == FONT_TYPE_VH)
    {
        if((Find = _BSearch(pFont->pp.ppFontCharsVH, pFont->NumChars, c)) != -1)
        {
            return pFont->pp.ppFontCharsVH[Find].Height;
        }
    }
    else            /* for fix height font */
    {
        return pFont->Height;
    }

    return 0;
}

/*************************************************************************
* Put char monochorom.
*************************************************************************/
void Font::PutChar(U16 c)
{
    GUI_CONST GUIChar_Prop GUI_PTR* pCharInfo = FindChar(c);
    GUI_Bitmap CharBmap  = {0};

    if(__NULL_ != pCharInfo)
    {
        //BytesPerLine      = pCharInfo->BytesPerLine;
        CharBmap.MapWidth	 = pCharInfo->Len;
        CharBmap.Width     = pCharInfo->Xadvance;
        CharBmap.Xoffset   = pCharInfo->Xoffset;
        CharBmap.pData     = pCharInfo->pData;
        CharBmap.XScale    = pFont->XMag;
        CharBmap.YScale    = pFont->YMag;
        CharBmap.Height    = pFont->Height;
        CharBmap.MapHeight = GetCharHeight(c);
        CharBmap.Yoffset   = _GetYoffset(c);
    }
    else
    {
        return;
    }
    //CharBmap.IsReverse();
    //Bitmap::IsReverse();

    GUI_Point p = {(GUI_TYPE_X)cursorX, (GUI_TYPE_Y)cursorY};//(GUI_TYPE_X)(r->y0 + FontHeight * FontYScale), (GUI_TYPE_Y)(r->x1- charwidth * FontXScale)};  //for persian
    switch(pFont->FontType & (~FONT_TYPE_VH))
    {
    case FONT_TYPE_MONO: CharBmap.nBpp = 1;
        Write(&CharBmap, (GUI_Point*)&p); break;//WritePixel(Char, charwidth, CharHeight, 1/*BytesPerLine*/, Xoffset, Yoffset, FontXScale, FontYScale, &p); break;

    case FONT_TYPE_AA2 : CharBmap.nBpp = 2;
        Write(&CharBmap, (GUI_Point*)&p); break;//WritePixel(Char, charwidth, CharHeight, 2/*BytesPerLine*/, Xoffset, Yoffset, FontXScale, FontYScale, &p); break;

    case FONT_TYPE_AA4 : CharBmap.nBpp = 4;
        Write(&CharBmap, (GUI_Point*)&p); break;//WritePixel(Char, charwidth, CharHeight, 4/*BytesPerLine*/, Xoffset, Yoffset, FontXScale, FontYScale, &p); break;
    }
}

/*************************************************************************
*
*
*************************************************************************/
void Font::SetTextColor(GUI_TYPE_COLOR color)
{
    SetColor1(color);
}

/*************************************************************************
*
*
*************************************************************************/
void Font::SetTextBgColor(GUI_TYPE_COLOR color)
{
    SetColor2(color);
}

/*************************************************************************
*
*
*************************************************************************/
U32 Font::GetTextColor()
{
    return Color.FgColor;
}

/*************************************************************************
*
*
*************************************************************************/
U32 Font::GetBgTextColor()
{
    return Color.BgColor;
}


/*************************************************************************
*
*
*************************************************************************/
GUI_TYPE_X Font::GetCursorX()
{
    return cursorX;
}

/*************************************************************************
*
*
*************************************************************************/
GUI_TYPE_Y Font::GetCursorY()
{
    return cursorY;
}

/*************************************************************************
*
*
*************************************************************************/
void Font::SetCursorX(GUI_TYPE_X x)
{
    cursorX = x;
}

/*************************************************************************
*
*
*************************************************************************/
void Font::SetCursorY(GUI_TYPE_Y y)
{
    cursorY = y;
}

/*************************************************************************
*
*
*************************************************************************/
void Font::SetCursor(GUI_TYPE_X x, GUI_TYPE_Y y)
{
    cursorX = x;
    cursorY = y;
}

