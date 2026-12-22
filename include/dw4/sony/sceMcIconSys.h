#ifndef DW4_SONY_SCEMCICONSYS_H
#define DW4_SONY_SCEMCICONSYS_H

/* The PS2 icon.sys record (libmc's sceMcIconSys) the save writes next to the data. */
struct sceMcIconSys {
    unsigned char Head[4];
    unsigned short Reserv1;
    unsigned short OffsLF;
    unsigned int Reserv2;
    unsigned int TransRate;
    int BgColor[4][4];
    float LightDir[3][4];
    float LightColor[3][4];
    float Ambient[4];
    char TitleName[68];
    char FnameView[64];
    char FnameCopy[64];
    char FnameDel[64];
    unsigned char Reserve3[512];
};

#endif
