#ifndef DW4_BEFONT_H
#define DW4_BEFONT_H

struct beFont;
struct beUnicodeObj;
struct igMetaEnum;
struct igMetaObject;
struct igNamedObjectInfo;
#ifdef __cplusplus
template <class T> struct igSmartPointer;
#endif

#ifdef __cplusplus
extern "C" {
#endif

void beFont_AddFontImages(struct beFont *self, struct igNamedObjectInfo *info);
igSmartPointer<struct beUnicodeObj> beFont_ConvertToUnicode(struct beFont *self, const char *text);
struct igMetaEnum *beFont_GetAlignEnum(void);
struct igMetaEnum *beFont_GetMessageEnum(void);
struct igMetaEnum *beFont_GetSwitchEnum(void);
void beFont_Prepare(struct beFont *self);


#ifdef __cplusplus
}
#endif

#endif
