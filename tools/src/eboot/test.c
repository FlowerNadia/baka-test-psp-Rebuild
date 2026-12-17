#include <stdint.h>
#include <stdbool.h>

void writePixelDataMap(char *ptrInput,char *ptrOutput) {
    uint16_t xPos = 0;
    //192x116 2bpp image (192*116*2) / 8
    for (int i = 0; i < 5568; i++) {
        *ptrOutput |= (ptrInput[i] & 0x03);
        *ptrOutput |= ((ptrInput[i] & 0x0C) << 2);
        ptrOutput++;
        *ptrOutput |= ((ptrInput[i] & 0x30) >> 4);
        *ptrOutput |= ((ptrInput[i] & 0xC0) >> 2);
        ptrOutput++;
        xPos += 4; //Advance 4 pixels, 2 bytes
        if (xPos >= 192) {
            ptrOutput += (512-192) / 2; //2 pixels per byte
            xPos = 0;
        }
    }
}

void writePixelDataStorySelect(char *ptrInput,char *ptrOutput) {
    uint16_t xPos = 0;
    //168x77 2bpp (168*77*2) / 8
    for (int i = 0; i < 3234; i++) {
        *ptrOutput |= (ptrInput[i] & 0x03);
        *ptrOutput |= ((ptrInput[i] & 0x0C) << 2);
        ptrOutput++;
        *ptrOutput |= ((ptrInput[i] & 0x30) >> 4);
        *ptrOutput |= ((ptrInput[i] & 0xC0) >> 2);
        ptrOutput++;
        xPos += 4; //Advance 4 pixels, 2 bytes
        if (xPos >= 168) {
            ptrOutput += (512-168) / 2; //2 pixels per byte
            xPos = 0;
        }
    }
}


extern "C" {
    void func1(uint16_t *charPTR,char *ptrOutput);
    //Make sure to compile -G0 otherwise this won't link with armips correctly
    //Hardcoded globals from asm code
    //Map select
    extern char global_ebootIMG49[];
    extern char global_ebootIMG50[];
    extern char global_ebootIMG51[];

    extern char global_ebootIMG53[];
    extern char global_ebootIMG54[];
    extern char global_ebootIMG55[];
    extern char global_ebootIMG56[];
    extern char global_ebootIMG57[];
    extern char global_ebootIMG58[];

    //Story select
    extern char global_ebootIMG61[];
    extern char global_ebootIMG62[];
    extern char global_ebootIMG63[];
    extern char global_ebootIMG64[];
    extern char global_ebootIMG65[];
    extern char global_ebootIMG66[];
    extern char global_ebootIMG67[];
    extern char global_ebootIMG68[];
    extern char global_ebootIMG69[];

}

void func1(uint16_t *charPTR,char *ptrOutput) {
    bool isValid = true;
    switch (charPTR[0]) {
        case 0x2001:
          writePixelDataMap(global_ebootIMG49,ptrOutput);
          break;
        case 0x2002:
          writePixelDataMap(global_ebootIMG50,ptrOutput);
          break;
        case 0x2003:
          writePixelDataMap(global_ebootIMG51,ptrOutput);
          break;

        case 0x2004:
          writePixelDataMap(global_ebootIMG53,ptrOutput);
          break;
        case 0x2005:
          writePixelDataMap(global_ebootIMG54,ptrOutput);
          break;
        case 0x2006:
          writePixelDataMap(global_ebootIMG55,ptrOutput);
          break;
        case 0x2007:
          writePixelDataMap(global_ebootIMG56,ptrOutput);
          break;
        case 0x2008:
          writePixelDataMap(global_ebootIMG57,ptrOutput);
          break;
        case 0x2009:
          writePixelDataMap(global_ebootIMG58,ptrOutput);
          break;
        //Char select
        case 0x2010:
          writePixelDataStorySelect(global_ebootIMG61,ptrOutput);
          break;
        case 0x2011:
          writePixelDataStorySelect(global_ebootIMG62,ptrOutput);
          break;
        case 0x2012:
          writePixelDataStorySelect(global_ebootIMG63,ptrOutput);
          break;
        case 0x2013:
          writePixelDataStorySelect(global_ebootIMG64,ptrOutput);
          break;
        case 0x2014:
          writePixelDataStorySelect(global_ebootIMG65,ptrOutput);
          break;
        case 0x2015:
          writePixelDataStorySelect(global_ebootIMG66,ptrOutput);
          break;
        case 0x2016:
          writePixelDataStorySelect(global_ebootIMG67,ptrOutput);
          break;
        case 0x2017:
          writePixelDataStorySelect(global_ebootIMG68,ptrOutput);
          break;
        case 0x2018:
          writePixelDataStorySelect(global_ebootIMG69,ptrOutput);
          break;

        default:
          isValid = false;
    }
    if (isValid) {
          //Make sure the the text printing routine later doesn't try and show
          //Invalid Characters
          charPTR[0] = 0xFFFF;
          charPTR[1] = 0xFFFF;
    }
}
