#include "PersianLang.h"
#include "PublicFont.h"
#include "PE_Map.h"
#include "PortGUI.h"
#include "FontStruct.h"
#include "Unicode.h"
#include "Language.h"

FontApi PersianApi = {
	__NULL_,
};

/*******************************************************************//*!*
* @berif State of persian letter("gaf, peh, che, zhe") in sentence. 
*	
*************************************************************************/
static U8 _PersianLetStat(GUI_UC_TYPE c)
{
   switch(c)
   {
      case 0x67E: return 43; /*peh*/
      case 0x686: return 44; /*che*/
      case 0x698: return 47; /*zhe*/
      case 0x6AF: return 48; /*gaf*/
			case 0x6CC: return 40; /*ye*/    /* add this line in 1402-01-30 */
   }
}

/*******************************************************************//*!*
* @berif for persian letter "gaf, peh, che, zhe"
*	
*************************************************************************/
static U8 _IsPersianLet(GUI_UC_TYPE c)
{
  if((c == 0x67E/*peh*/) || (c == 0x686/*che*/) || (c == 0x698/*zhe*/) || (c == 0x6AF/*gaf*/)
			|| (c == 0x6CC/*ye*/))   /* add this line in 1402-01-30 */
  {
      return __TRUE_;
  }

  return __FALSE_;
}

/*************************************************************************
* c is persian character?
*************************************************************************/
U8 IsPerArabic(GUI_UC_TYPE c)
{
	if((c>0x620 && c<0x64B) || (c == 0x6A9/*kaf*/) || _IsPersianLet(c) || (c == 0x6C0/*hamzeh*/) || (c == 0x6CC/*yeh*/))
	{
		 return LANGUAGE_PERSIAN_ARABIC;
  }
	
	return LANGUAGE_UNKNOWN;
}


/*************************************************************************
* if first of string frstStr == 1 else frstStr ==0
*
*	  Pstat	|	Nstat	|	stat
*	 -------+-------+------
*	    0	  |	  0	  | 	0				curnLet, don't attach to prevLet and nextLet
*	    0	  |	  1	  | 	1				curnLet, don't attach to prevLet and attach to nextLet
*	    1	  |	  0	  | 	2				curnLet, attach to prevLet and don't attach to nextLet
*	    1	  |	  1	  | 	3				curnLet, attach to prevLet and nextLet
*	
*************************************************************************/
U16 /*Font::*/EncodePE(GUI_CONST char GUI_PTR *str, U8 frstStr)
{	
	U8  Pstat=0, stat=0, Nstat=0;
  GUI_UC_TYPE prevLet = 0x621;                       /* previous persian character register. */
  GUI_UC_TYPE nextLet = 0x621;                       /* next persian character register.     */
	GUI_UC_TYPE curnLet=0;

	if((__NULL_ == str) || (__NULL_ == *str))
	{
		 return 0;
  }


	/* previous of character. */
	if(0 == frstStr)                                   
	{
		 if(Unicode_GetCharNumByte(*(str-1)) == 1)       /* agar 2 byte gabli yek harf 1 byti bashad yani byte badi an(harf ghabli) niz yek harf tak byti ast. */
		 {
			  prevLet = *(str-1); 
     }
		 else if(Unicode_GetCharNumByte(*(str-2)) == 2)       /* agar harf ghabli 2 byti bashad yani yek harf farsi ast. */
		 {
		    prevLet = Unicode_GetChar(str-2);
		 }
		 else
		 {
			  return (U16)'?';
     }
  }

  curnLet = Unicode_GetChar(str);
	str += Unicode_GetCharNumByte(*str);//GetCharNumByte(*str);		
	switch(curnLet)
 	{	
		case 0x6A9:  curnLet = 0x643; break; // ke		
	}

	nextLet  = Unicode_GetChar(str);
 	switch(nextLet)
 	{	
		case 0x6A9:   nextLet = 0x643; break; // ke
	}
	if((curnLet > 0x620 && curnLet < 0x64B) || (__TRUE_ == _IsPersianLet(curnLet)))
	{	
		  if(prevLet > 0x620 && prevLet < 0x64B)
		  {
		      Pstat = PEmap[prevLet-0x621][5];      /* 1: prevLet attach to curnLet -- 0: prevLet don't attach to curnLet   */
	    }
      else if(__TRUE_ == _IsPersianLet(prevLet))
      {
          Pstat = PEmap[_PersianLetStat(prevLet)][5];
      }
		  else
		  {
		  	  Pstat = 0;
		  }
		    			
		  if(nextLet > 0x620 && nextLet < 0x64B)
		  {
		      Nstat = PEmap[nextLet-0x621][4];      /* 1: nextLet attach to curnLet -- 0: nextLet don't attach to curnLet */
		  }
      else if(__TRUE_ == _IsPersianLet(nextLet))
      {
          Nstat = PEmap[_PersianLetStat(nextLet)][4];
      }
		  else
		  {
		  	  Nstat = 0;
		  }
		  
		  stat = (Nstat<<1) | Pstat;		  /* tashkise halate caractere jari tanha aval ya akhar ya vasat. */
      if(__TRUE_ == _IsPersianLet(curnLet))
      {
          return PEmap[_PersianLetStat(curnLet)][stat];
      }
			return(PEmap[curnLet-0x621][stat]);
	}

	return curnLet;
}

/*************************************************************************
*	
*************************************************************************/
U32 PixlSizeTxtPE(GUI_CONST GUIFont_Prop GUI_PTR *pFont, GUI_CONST char GUI_PTR *str, U16 Len)
{
	U32 PixelSize=0;
	if((__NULL_ == str) || (__NULL_ == *str) || (__NULL_ == pFont) || (Len == 0))
	{
		 return 0;
  }
	
	PixelSize += GUI_GetCharLen(pFont, EncodePE(str, 1));     /* first character of persian font. */
	str += Unicode_GetCharNumByte(*str);
	for(Len--; (*str) && (Len>0); Len--)                      /* Len--: because of befor for one character used.  */
	{
		 PixelSize += GUI_GetCharLen(pFont, EncodePE(str, 0));
		 str += Unicode_GetCharNumByte(*str);	
	}
	
	return PixelSize;
}
