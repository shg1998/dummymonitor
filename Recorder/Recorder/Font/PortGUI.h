/****************************************Copyright (c)****************************************************
**								   http://
**--------------File Info---------------------------------------------------------------------------------
** File name:           PortGUI.h
** Last modified Date:  2014-06-24            //1393-04-03
** Last Version:        V1.00
** Descriptions:        The GuiPort Header
**
**--------------------------------------------------------------------------------------------------------
** Created by:          Mohamamd Shokri
** Created date:        2014-06-24            //1393-04-03
** Version:             V1.00
** Descriptions:        
**
**--------------------------------------------------------------------------------------------------------     
1. LCD TYPE => LCDSSD1289
2. TOUCH or MOUSE
*********************************************************************************************************/
#ifndef _GUI_PORT_H__
#define _GUI_PORT_H__

#ifdef __cplusplus
extern "C" {
#endif

/****************/
#define GUI_ANIMATION

/****************/
#define MEM_DRAW_TOOLS 1
#define GUI_WINSUPPORT
#if defined (_MSC_VER) 
   #define GUI_MOUSESUPPORT
#elif defined (Q_OS_WIN) || (defined Q_OS_LINUX) //#ifdef Q_OS_MACX
   #define GUI_MOUSESUPPORT
#else
   #define GUI_TOUCHSUPPORT 
#endif

#ifndef GUI_KEYSUPPORT
#define   GUI_KEYSUPPORT
#endif

/************/
//#define LCDSSD1289
//#define LCD1788   
//#define LCD_B9    
/************/

	
/************/
#define GUI_SCROLLBAR 
#if defined GUI_SCROLLBAR
 //#define GUI_WINSCROOLBAR                //for have scollbar in window wiget 
#endif	
 

/************/
	
//*************************************
//******* GUI variable type ***********
//*************************************
typedef signed char        S8;
typedef unsigned char      U8;
typedef short              S16;
typedef unsigned short     U16;
typedef int                S32;
typedef unsigned int       U32;
typedef long long          S64;
typedef unsigned long long U64;
typedef float              F32;
typedef double             F64;
typedef unsigned char      BIT;
typedef U8                 GUI_BOOL;
  
//*************************************
//******* Orientation Display *********
//*************************************
#define DISP_ORIENTATION  0  /* angle 0 90 */

//#elif defined (_MSC_VER) || defined (Q_OS_WIN) || (defined Q_OS_LINUX)
  #define LCD_LENGTH 380//530
  #define LCD_HEIGHT (1728)
//#endif

#if( DISP_ORIENTATION == 90 ) || ( DISP_ORIENTATION == 270 )
     #define  GUI_LCD_LENGTH  LCD_HEIGHT 
     #define  GUI_LCD_HEIGHT  LCD_LENGTH
#elif( DISP_ORIENTATION == 0 ) || ( DISP_ORIENTATION == 180 )
     #define  GUI_LCD_LENGTH  LCD_LENGTH
     #define  GUI_LCD_HEIGHT  LCD_HEIGHT 
#endif

#define LCD_TYPE_X   S32
//#if(GUI_LCD_LENGTH > 127)
//		#define LCD_TYPE_X   S16                                   /* if WM want Support Multi LCD 'LCD_TYPE_X', 'LCD_TYPE_Y' exist limitation, Unless the maximum size to be considered..*/
//#else 
//		#define LCD_TYPE_X   S8
//#endif

#define LCD_TYPE_Y   S32
//#if(GUI_LCD_HEIGHT > 127)
//		#define LCD_TYPE_Y   S16
//#else 
//		#define LCD_TYPE_Y   S8
//#endif

#define GUI_TYPE_X LCD_TYPE_X
#define GUI_TYPE_Y LCD_TYPE_Y
//*************************************
//******* Orientation Display *********
//*************************************

#define  __INLINE_      //__attribute__((always_inline))//__inline //__attribute__((always_inline))

#if   defined ( __CC_ARM )
  #define __ASM            __asm                                      /*!< asm keyword for ARM Compiler          */
  #define __INLINE         __inline                                   /*!< inline keyword for ARM Compiler       */
  #define __STATIC_INLINE  static __inline

#elif defined ( __ICCARM__ )
  #define __ASM            __asm                                      /*!< asm keyword for IAR Compiler          */
  #define __INLINE         inline                                     /*!< inline keyword for IAR Compiler. Only available in High optimization mode! */
  #define __STATIC_INLINE  static inline

#elif defined ( __TMS470__ )
  #define __ASM            __asm                                      /*!< asm keyword for TI CCS Compiler       */
  #define __STATIC_INLINE  static inline

#elif defined ( __GNUC__ )
  #define __ASM            __asm                                      /*!< asm keyword for GNU Compiler          */
  #define __INLINE         inline                                     /*!< inline keyword for GNU Compiler       */
  #define __STATIC_INLINE  static inline

#elif defined ( __TASKING__ )
  #define __ASM            __asm                                      /*!< asm keyword for TASKING Compiler      */
  #define __INLINE         inline                                     /*!< inline keyword for TASKING Compiler   */
  #define __STATIC_INLINE  static inline

#endif


//#define GUI_DEBUG(s) 
										 

#define GUI_FIX_SKIN        TRUE

#define GUI_UC_TYPE U16
#ifndef GUI_COLORS_SKIN
  #define GUI_COLORS_SKIN  
#endif 
#define GUI_TYPE_COLOR       U32                   //chon bazi lcd ha 16 biti v bazi lcd ha 24 biti hastand
#define LCD_BPP_LAYER_0      16                    /* Bits Per Pixel*/
#if((LCD_BPP_LAYER_0>8)&&(LCD_BPP_LAYER_0<=16))
  #define LCD_COLOR_TYPE U16
#endif

#define CONST      const
#define GUI_CONST  const

typedef struct GUI_Rect
{
	GUI_TYPE_X x0, x1;
	GUI_TYPE_Y y0, y1;
}GUI_Rect;

typedef struct GUI_Point
{
	GUI_TYPE_X x;
	GUI_TYPE_Y y;
}GUI_Point;

extern GUI_Rect GUI_ClipRect;


#define GUI_LOCK()      
#define GUI_UNLOCK()   


//enum GUI_IMAGE_COLOR_TYPE
#define GUI_COLOR_TYPE_RGBA_8     0
#define GUI_COLOR_TYPE_BGRA_8     1
#define GUI_COLOR_TYPE_RGB_8      2
#define GUI_COLOR_TYPE_BGR_8      3
#define GUI_COLOR_TYPE_RGBA_16    4
#define GUI_COLOR_TYPE_BGRA_16    5
#define GUI_COLOR_TYPE_RGB_16     6
#define GUI_COLOR_TYPE_BGR_16     7
#define GUI_COLOR_TYPE_RGB_24     10
#define GUI_COLOR_TYPE_BGR_24     11
#define GUI_COLOR_TYPE_RGBA_32    12
#define GUI_COLOR_TYPE_BGRA_32    13
#define GUI_COLOR_TYPE_RGB_32     14
#define GUI_COLOR_TYPE_BGR_32     15
typedef struct GUIImage_Prop {
  U32 Width;
  U32 Height;
  U32 DataSize;
  U8  Bpp;          /* Byte Per Pixel */
  U32 TypeColor;    /* GUI_COLOR_TYPE_RGBA_8, GUI_COLOR_TYPE_RGBA_16, ... */
  U8 *ImgData;
}GUIImage_Prop;


/* Text alignment flags, horizontal */
#define GUI_HORIZONTAL  (3<<0)
#define GUI_LEFT        (0<<0)
#define GUI_RIGHT	    (1<<0)
#define GUI_CENTER	    (2<<0)
#define GUI_HCENTER	    (3<<1)//GUI_CENTER  /* easier to remember :-)  */

/* Text alignment flags, vertical */
#define GUI_VERTICAL    (3<<2)
#define GUI_TOP	        (1<<4)//(0<<2)
#define GUI_BOTTOM	    (1<<2)
#define GUI_BASELINE    (2<<2)
#define GUI_VCENTER     (3<<2)

#define __TRUE_       1
#define GUI_TRUE      __TRUE_
#define __FALSE_      0
#define GUI_FALSE     __FALSE_
#define GUI_PTR                     //dar pointer hayi ke const hastand be kar miravad. const int *a; => const int GUI_PTR *a;
#define __NULL_       0
#define GUI_NULL      __NULL_
#define GUI_ENABLE    GUI_TRUE
#define GUI_DISABLE   GUI_FALSE


#define GUI_NUM_LAYER       1                  //Number of GUI layer.
#define GUI_LAYER_0         0
#define GUI_LAYER_1         1
#define GUI_LAYER_2         2
#define GUI_LAYER_3         3

#if(GUI_NUM_LAYER==1)
  #if defined (_MSC_VER) ||  defined (Q_OS_WIN) || (defined Q_OS_LINUX) //&& (_MSC_VER >= 1020)
    #define LCD_PALETTE       888//888//M323//

  #elif defined (LCD_B9)
    #define LCD_PALETTE       888//M323//888 // M323//

  #else
    #define LCD_PALETTE       565 
  #endif

#elif(GUI_LAYER > 1)
  #define LCD_PALETTE       565
  #define LCD_PALETTE_1     565              /* Layer 1 */
  #define LCD_PALETTE_2     565              /* Layer 2 */
  #define LCD_PALETTE_3     565              /* Layer 3 */
	#define LCD_PALETTE_4     565              /* Layer 4 */
#endif

#define GUI_EXTRA_EVENT 1

/* Text alignment flags, horizontal */
#define GUI_ALIGN_HORIZONTAL   (0x3)
#define GUI_ALIGN_LEFT         (0x0)
#define GUI_ALIGN_RIGHT	       (0x1)
#define GUI_ALIGN_HCENTER	     (0x2)

/* Text alignment flags, vertical */
#define GUI_ALIGN_VERTICAL   	 (0x3<<2)
#define GUI_ALIGN_TOP	         (0x0)
#define GUI_ALIGN_BOTTOM	     (0x1<<2)
#define GUI_ALIGN_VCENTER      (0x1<<3)
/*#define GUI_ALIGN_BASELINE     (2<<2)*/

#define GUI_ALIGN_CENTER	     (GUI_ALIGN_VCENTER | GUI_ALIGN_HCENTER)
/******************* WM Flag *********************/


// https://www.rapidtables.com/web/color/RGB_Color.html
#define TRANSPARENT        0xFF000000
#define YELLOW24           0xFFFF00
#define YELLOW_GREEN24     0x9ACD32
#define GOLD24 	           0xFFD700
#define WHITE24 		       0xFFFFFF
#define MAGENTA24 		     0xff00ff	
#define DARK_MAGENTA 	     0x8B008B
#define BLACK24     	     0x000000	
#define RED24  				     0xff0000	
#define BLACK24 			     0x000000	
#define SKY_BLUE24         0x87CEEB
#define LIGHT_BLUE24 	     0xADD8E6
#define BLUE24 				     0x0000ff	
#define DARK_BLUE24        0x00008B
#define MIDNIGHT_BLUE24    0x191970
//#define LIGHT_BLUE24       0x00c0c0	
#define GRAY24 				     0xF0F0F0/*0x7F7F7F	          */
#define DARK_GRAY24 	     0xa9a9a9/*0xD0CCC8, 0x7F7F7F	*/
#define DARK_GRAY24_2	     0x535353
#define DARK_TURQUOISE24   0x00CED1 /* firoze'ei*/
#define GREEN24 			     0x00FF00	
#define FOREST_GREEN24     0x228B22
#define DARK_GREEN24       0x2C3F00
#define PINK24             0xFFC0CB
#define HOTPINK24          0xFF69B4
#define DEEPPINK24         0xFF00B3
#define VIOLET24           0x8D38C9
#define CYAN24             0x00FFFF
#define SILVER24           0xC0C0C0
#define DARK_CYNE24        0x008B8B
#define LIGHT_CAYN24     	 0xE0FFFF
#define ORANGE24           0xFFA500
#define ORANGE_RED24       0xFF4500
#define SADDLE_BROWN24     0x8B4513
#define CHOCOLATE24        0xD2691E
#define BROWN24            0xA52A2A
//*************************************
//*** BitPerPixel for color palette ***
//*************************************
#define BPP_R 5       //BitPerPixel for Red color
#define BPP_G 6       //BitPerPixel for Red color
#define BPP_B 5       //BitPerPixel for Red color

//*************************************
//********** BMP Structure ************
//*************************************
typedef struct BmpInfo{
        //char bm[2];
    int file_sz;//offset
		U16 reserv;
		U16 reserv1;
		U32 header_sz;            //Ah -> adressi ke dar file bmp data in fild mojod mibashad
		U32 siz_head;
    int width;               //12h
    int hight;              //16h
		U16 numOfPlan;
    U16 Bpp;                 //1Ch //Bit Per Pixel
    U32 compress_type;       //1E
    U32 raw_sz;              //22h
    int H_res;               //26 //H_resolution
    int V_res;               //2A //V_resolution
		U32 numOfColor;
		U32 numOfImporColor;
  }BMPInfo;

	
/*************************************
********** Clip Function *************
*************************************/
U8 SetGUIClipRect(GUI_Rect r);
GUI_Rect GetGUIClipRect(void);

extern U32 RGB16To24(U16 RGB16);



#ifdef __cplusplus
}
#endif

#endif

