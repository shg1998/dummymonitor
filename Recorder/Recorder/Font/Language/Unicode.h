#ifndef __UTF8_ENCODE_H_
#define __UTF8_ENCODE_H_

#ifdef __cplusplus
extern "C" {
#endif

//#include "RTL.h"
#include "PortGUI.h"
	
extern U8 Unicode_GetCharNumByte(U16 c);	
GUI_UC_TYPE Unicode_GetChar(GUI_CONST char GUI_PTR *str);
	
#ifdef __cplusplus
}
#endif
	
#endif
	
	