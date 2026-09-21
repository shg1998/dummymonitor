#include "Unicode.h"

#define UTF8     1
#define UTF16    2
#define UTF32    3
#define UNICODE UTF8

static U8 UTF8_GetCharNumByte(U16 c);
static U32 UTF8ToUnicodeChar(GUI_CONST char GUI_PTR *str);
/*********************************************************************
*  @berif Return Number of byte for current char.
*********************************************************************/
U8 Unicode_GetCharNumByte(U16 c)                   
{
	#if(UNICODE==UTF8)
  return UTF8_GetCharNumByte(c);
	#else
	return 0;
	#endif
}

/*********************************************************************
*  @berif Return a character.
*********************************************************************/
GUI_UC_TYPE Unicode_GetChar(GUI_CONST char GUI_PTR *str)                   
{
	#if(UNICODE==UTF8)
  return (U16)UTF8ToUnicodeChar(str);
	#else
	return 0;
	#endif
}

/*********************************************************************
*  @berif Return Number of byte for current char.
*********************************************************************/
static U8 UTF8_GetCharNumByte(U16 c)
{
  if ((c & 0x80) == 0)
	{
    return 1;
  }
	else if ((c & 0xE0) == 0xC0)
	{
    return 2;
  }
	else if ((c & 0xF0) == 0xE0)
	{
    return 3;
  }
	
	//debug("wrong character of UTF_8/n")
  return 0;
}


/*********************************************************************
* if UTF-8 return Unicode.
*********************************************************************/
static U32 UTF8ToUnicodeChar(GUI_CONST char GUI_PTR *str)
{
	 int charcode = 0;
	 int i=0;
	 int t = (U8)str[i++];

	 int high_bit_mask = (1 << 6) -1;
	 int high_bit_shift = 0;
	 int total_bits = 0;
	 const int other_bits = 6;
	
	 if (t < 128)
	 {
		  return t;
	 }

	 while((t & 0xC0) == 0xC0)
	 {
		  t <<= 1;
		  t &= 0xff;
		  total_bits += 6;
		  high_bit_mask >>= 1;
		  high_bit_shift++;
		  charcode <<= other_bits;
		  charcode |= /*coded.front()*/ str[i++] & ((1 << other_bits)-1);
		  //coded.pop_front();
	 }
	 charcode |= ((t >> high_bit_shift) & high_bit_mask) << total_bits;
	 return charcode;
}

/*********************************************************************
* if UTF-8 return Unicode else if english character return 0.
*
*********************************************************************/
//U16 UTF_8ToUnicode(U8 Char0, U8 Char1)
//{
//	U16 Unicod=0x0600;

//	if(Char0 == 0)//__NULL_)
//	{
//		 return 0;//__NULL_;
//	}
//	if(Char0 >= 127)
//  {
//		 Unicod=0x0600;
//		 switch(Char0)
//		 {
//			  case 0xD8: return Unicod += (Char1 - 0x80);
//			  case 0xD9: return Unicod += (Char1 - 0x40);
//			  case 0xDA: return Unicod += (Char1 - 0x00);
//		 }

//     return Unicod;
//  }

//  return Char0;
//}

/*********************************************************************
* if UTF-8 return Unicode else if english character return 0.
*********************************************************************/
//U16 UTF8ToUnicode(GUI_CONST char GUI_PTR *str)
//{
//	U16 Unicod=0x0600;
//  U8 c = *str;
//	
//	if(c == 0)
//	{
//		 return 0;
//	}
//	if(c >= 127)
//  {
//		 Unicod=0x0600;
//		 str++;
//		 switch(c)
//		 {
//			  case 0xD8: return Unicod += ((*str) - 0x80);
//			  case 0xD9: return Unicod += ((*str) - 0x40);
//			  case 0xDA: return Unicod += ((*str) - 0x00);
//		 }

//     return Unicod;
//  }

//  return c;
//}

////#include <iostream>
//#include <stdio.h>
////#include <deque.h>

//int array[10];
//void unicode_to_utf8(unsigned int charcode)
//{
////	 std::deque<int> d;
//	 int i =0;
//	 if (charcode < 128)
//	 {
//		  //d.push_back(charcode);
//		  array[i++]= charcode;

//	 }
//	 else
//	 {
//		  int first_bits = 6;
//		  const int other_bits = 6;
//		  int first_val = 0xC0;
//		  int t = 0;
//		  //int Or = 128;
//		  while (charcode >= (1 << first_bits))
//		  {
//				{
//					 t = 128 | (charcode & ((1 << other_bits)-1));
//					 charcode >>= other_bits;
//					 first_val |= 1 << (first_bits);
//					 first_bits--;
//				}
//				 array[i++]= t;//d.push_front(t);
//				//first_val = 0xe0;
//		  }
//		  t = first_val | charcode;
//		  array[i++]= t;//d.push_front(t);
//	 }
//  //	 return d;
//}


//int utf8_to_unicode(int a[])//std::deque<int> &coded)
//{
//	 int charcode = 0;
//	 int i=0;
//	 int t = a[i++];//coded.front();
//	 //coded.pop_front();
//	 if (t < 128)
//	 {
//		  return t;
//	 }
//	 int high_bit_mask = (1 << 6) -1;
//	 int high_bit_shift = 0;
//	 int total_bits = 0;
//	 const int other_bits = 6;
//	 while((t & 0xC0) == 0xC0)
//	 {
//		  t <<= 1;
//		  t &= 0xff;
//		  total_bits += 6;
//		  high_bit_mask >>= 1;
//		  high_bit_shift++;
//		  charcode <<= other_bits;
//		  charcode |= /*coded.front()*/ a[i++] & ((1 << other_bits)-1);
//		  //coded.pop_front();
//	 }
//	 charcode |= ((t >> high_bit_shift) & high_bit_mask) << total_bits;
//	 return charcode;
//}

//int main()
//{
//	int charcode;
//    //int a[2] = {0xd9, 0x98};
//	int a[4] = {0xf0, 0x9f, 0x8a, 0x90};
//	printf("Enter unicode value:\n") ;
//	scanf("%x", &charcode);
//	unicode_to_utf8(charcode);
//	printf("%x %x %x %x\n", array[0], array[1], array[2], array[3]) ;
//	printf("%x \n", utf8_to_unicode(a));
//	
//}