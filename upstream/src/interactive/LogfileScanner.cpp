#include "interactive/LogfileScanner.h"
#include "interactive/fr_package.h"
#include "rules/BoardRules.h"
#include "rules/ClearanceMatrix.h"
#include "rules/Nets.h"
#include "rules/Net.h"
#include "rules/NetClass.h"
#include "board/BoardObservers.h"
#include "board/ItemSelectionFilter.h"
#include "library/Padstack.h"
#include "rules/ViaInfos.h"
#include "rules/NetClasses.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/FloatPoint.h"
#include "board/Layer.h"
#include "board/BasicBoard.h"
#include "board/LayerStructure.h"
#include "board/Components.h"
#include "board/Communication.h"
#include "library/BoardLibrary.h"
#include "library/Padstacks.h"
#include "library/Packages.h"
#include "library/Package.h"
#include "library/LogicalParts.h"
#include "library/LogicalPart.h"
#include "board/RoutingBoard.h"
#include "board/FixedState.h"
#include "board/SearchTreeManager.h"
#include "board/ShapeSearchTree.h"
#include "board/ConductionArea.h"
#include "board/Item.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Direction.h"
#include "geometry/planar/IntPoint.h"
#include "rules/ViaInfo.h"
#include "rules/ViaRule.h"
#include "interactive/BoardHandling.h"
#include "interactive/Settings.h"
#include "interactive/AutorouteSettings.h"
#include "interactive/ScreenMessages.h"
#include "interactive/RatsNest.h"
#include "board/CoordinateTransform.h"
#include "boardgraphics/GraphicsContext.h"
#include "gui/BoardPanel.h"
#include "gui/BoardFrame.h"
#include "boardgraphics/CoordinateTransform.h"
#include "designformats/specctra/CoordinateTransform.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"

namespace interactive {
QString LogfileScanner::ZZ_CMAP_PACKED = java::fr_qstring(([](){ static const char16_t _d[] = { 0x0009, 0x0000, 0x0001, 0x0003, 0x0001, 0x0002, 0x0001, 0x0000, 0x0001, 0x0003, 0x0001, 0x0001, 0x0012, 0x0000, 0x0001, 0x0003, 0x0002, 0x0000, 0x0001, 0x0006, 0x0001, 0x0007, 0x0005, 0x0000, 0x0001, 0x0005, 0x0001, 0x000c, 0x0001, 0x0000, 0x0001, 0x000a, 0x0001, 0x0009, 0x0001, 0x0004, 0x0001, 0x000b, 0x0009, 0x0008, 0x0007, 0x0000, 0x001a, 0x0007, 0x0004, 0x0000, 0x0001, 0x0007, 0x0001, 0x0000, 0x001a, 0x0007, 0xff85, 0x0000 }; return _d; })(), 54);

QString LogfileScanner::ZZ_ACTION_PACKED_0 = java::fr_qstring(([](){ static const char16_t _d[] = { 0x0001, 0x0000, 0x0001, 0x0001, 0x0002, 0x0002, 0x0003, 0x0003, 0x0001, 0x0004, 0x0001, 0x0001, 0x0001, 0x0004, 0x0001, 0x0001, 0x0003, 0x0000, 0x0001, 0x0005, 0x0002, 0x0000, 0x0001, 0x0005, 0x0001, 0x0000 }; return _d; })(), 26);

QString LogfileScanner::ZZ_ROWMAP_PACKED_0 = java::fr_qstring(([](){ static const char16_t _d[] = { 0x0000, 0x0000, 0x0000, 0x000d, 0x0000, 0x001a, 0x0000, 0x000d, 0x0000, 0x0027, 0x0000, 0x0034, 0x0000, 0x0041, 0x0000, 0x004e, 0x0000, 0x005b, 0x0000, 0x0068, 0x0000, 0x0075, 0x0000, 0x0082, 0x0000, 0x008f, 0x0000, 0x009c, 0x0000, 0x0068, 0x0000, 0x00a9, 0x0000, 0x00b6, 0x0000, 0x009c, 0x0000, 0x00c3 }; return _d; })(), 38);

QString LogfileScanner::ZZ_TRANS_PACKED_0 = java::fr_qstring(([](){ static const char16_t _d[] = { 0x0001, 0x0002, 0x0001, 0x0003, 0x0002, 0x0004, 0x0001, 0x0005, 0x0001, 0x0002, 0x0001, 0x0006, 0x0001, 0x0007, 0x0001, 0x0008, 0x0001, 0x0007, 0x0001, 0x0009, 0x0001, 0x000a, 0x0001, 0x000b, 0x000f, 0x0000, 0x0001, 0x0004, 0x000e, 0x0000, 0x0001, 0x0007, 0x0001, 0x000c, 0x0004, 0x0007, 0x0001, 0x0000, 0x0001, 0x0007, 0x0001, 0x0000, 0x0001, 0x000d, 0x0001, 0x0003, 0x0001, 0x0004, 0x0001, 0x000d, 0x0001, 0x0006, 0x0001, 0x000d, 0x0004, 0x0006, 0x0001, 0x000d, 0x0001, 0x0006, 0x0001, 0x000d, 0x0004, 0x0000, 0x0001, 0x0007, 0x0001, 0x0000, 0x0004, 0x0007, 0x0001, 0x0000, 0x0001, 0x0007, 0x0009, 0x0000, 0x0001, 0x0008, 0x0001, 0x000e, 0x0001, 0x0000, 0x0001, 0x0008, 0x0009, 0x0000, 0x0001, 0x0008, 0x0002, 0x0000, 0x0001, 0x000a, 0x0009, 0x0000, 0x0001, 0x000f, 0x0001, 0x000e, 0x0001, 0x0000, 0x0001, 0x000f, 0x0009, 0x0000, 0x0001, 0x000f, 0x0002, 0x0000, 0x0001, 0x000f, 0x0001, 0x0000, 0x0005, 0x0010, 0x0001, 0x0011, 0x0007, 0x0010, 0x0001, 0x000d, 0x0001, 0x0003, 0x0001, 0x0004, 0x000a, 0x000d, 0x0008, 0x0000, 0x0001, 0x0012, 0x0002, 0x0000, 0x0001, 0x0012, 0x0001, 0x0000, 0x0005, 0x0010, 0x0001, 0x0013, 0x0007, 0x0010, 0x0004, 0x0000, 0x0001, 0x0004, 0x0001, 0x0011, 0x0007, 0x0000, 0x0004, 0x0010, 0x0001, 0x0004, 0x0001, 0x0013, 0x0007, 0x0010 }; return _d; })(), 158);

java::Array<QString> LogfileScanner::ZZ_ERROR_MSG({QString::fromUtf8("\x55\x6e\x6b\x6f\x77\x6e\x20\x69\x6e\x74\x65\x72\x6e\x61\x6c\x20\x73\x63\x61\x6e\x6e\x65\x72\x20\x65\x72\x72\x6f\x72", 29), QString::fromUtf8("\x45\x72\x72\x6f\x72\x3a\x20\x63\x6f\x75\x6c\x64\x20\x6e\x6f\x74\x20\x6d\x61\x74\x63\x68\x20\x69\x6e\x70\x75\x74", 28), QString::fromUtf8("\x45\x72\x72\x6f\x72\x3a\x20\x70\x75\x73\x68\x62\x61\x63\x6b\x20\x76\x61\x6c\x75\x65\x20\x77\x61\x73\x20\x74\x6f\x6f\x20\x6c\x61\x72\x67\x65", 35)});

QString LogfileScanner::ZZ_ATTRIBUTE_PACKED_0 = java::fr_qstring(([](){ static const char16_t _d[] = { 0x0001, 0x0000, 0x0001, 0x0009, 0x0001, 0x0001, 0x0001, 0x0009, 0x0007, 0x0001, 0x0003, 0x0000, 0x0001, 0x0001, 0x0002, 0x0000, 0x0001, 0x0001, 0x0001, 0x0000 }; return _d; })(), 20);

java::Array<int32_t> LogfileScanner::ZZ_CMAP = LogfileScanner::zzUnpackCMap(LogfileScanner::ZZ_CMAP_PACKED);

java::Array<int32_t> LogfileScanner::ZZ_ACTION = LogfileScanner::zzUnpackAction();

java::Array<int32_t> LogfileScanner::ZZ_ROWMAP = LogfileScanner::zzUnpackRowMap();

java::Array<int32_t> LogfileScanner::ZZ_TRANS = LogfileScanner::zzUnpackTrans();

java::Array<int32_t> LogfileScanner::ZZ_ATTRIBUTE = LogfileScanner::zzUnpackAttribute();

LogfileScanner::LogfileScanner(java::io::Reader* in) {
    this->zzLexicalState = this->YYINITIAL;
    this->zzBuffer = java::Array<int32_t>(this->ZZ_BUFFERSIZE);
    this->zzAtBOL = true;
    (java::fr_assign(this->zzReader, in));
}

LogfileScanner::LogfileScanner(java::io::InputStream* in) : LogfileScanner(new java::io::InputStreamReader(in)) {

}

LogfileScanner::LogfileScanner() {
    this->zzLexicalState = this->YYINITIAL;
    this->zzBuffer = java::Array<int32_t>(this->ZZ_BUFFERSIZE);
    this->zzAtBOL = true;
}

java::Array<int32_t> LogfileScanner::zzUnpackAction() {
    java::Array<int32_t> result = java::Array<int32_t>(19);
    int32_t offset = java::fr_num(0);
    (java::fr_assign(offset, LogfileScanner::zzUnpackAction(LogfileScanner::ZZ_ACTION_PACKED_0, java::fr_num(offset), result)));
    return result;
}

int32_t LogfileScanner::zzUnpackAction(QString packed, int32_t offset, java::Array<int32_t> result) {
    int32_t i = java::fr_num(0);
    int32_t j = java::fr_num(offset);
    int32_t l = java::fr_num(packed.length());
    while ((java::fr_cmp(i, l) < 0)) {
            int32_t count = java::fr_num(static_cast<int32_t>(packed.at(i++).unicode()));
            int32_t value = java::fr_num(static_cast<int32_t>(packed.at(i++).unicode()));
            do             (java::fr_assign(result[j++], value)); while ((java::fr_cmp(--count, 0) > 0));
        }
    return java::fr_num(j);
}

java::Array<int32_t> LogfileScanner::zzUnpackRowMap() {
    java::Array<int32_t> result = java::Array<int32_t>(19);
    int32_t offset = java::fr_num(0);
    (java::fr_assign(offset, LogfileScanner::zzUnpackRowMap(LogfileScanner::ZZ_ROWMAP_PACKED_0, java::fr_num(offset), result)));
    return result;
}

int32_t LogfileScanner::zzUnpackRowMap(QString packed, int32_t offset, java::Array<int32_t> result) {
    int32_t i = java::fr_num(0);
    int32_t j = java::fr_num(offset);
    int32_t l = java::fr_num(packed.length());
    while ((java::fr_cmp(i, l) < 0)) {
            int32_t high = java::fr_num((static_cast<int32_t>(packed.at(i++).unicode()) << 16));
            (java::fr_assign(result[j++], (high | static_cast<int32_t>(packed.at(i++).unicode()))));
        }
    return java::fr_num(j);
}

java::Array<int32_t> LogfileScanner::zzUnpackTrans() {
    java::Array<int32_t> result = java::Array<int32_t>(208);
    int32_t offset = java::fr_num(0);
    (java::fr_assign(offset, LogfileScanner::zzUnpackTrans(LogfileScanner::ZZ_TRANS_PACKED_0, java::fr_num(offset), result)));
    return result;
}

int32_t LogfileScanner::zzUnpackTrans(QString packed, int32_t offset, java::Array<int32_t> result) {
    int32_t i = java::fr_num(0);
    int32_t j = java::fr_num(offset);
    int32_t l = java::fr_num(packed.length());
    while ((java::fr_cmp(i, l) < 0)) {
            int32_t count = java::fr_num(static_cast<int32_t>(packed.at(i++).unicode()));
            int32_t value = java::fr_num(static_cast<int32_t>(packed.at(i++).unicode()));
            value--;
            do             (java::fr_assign(result[j++], value)); while ((java::fr_cmp(--count, 0) > 0));
        }
    return java::fr_num(j);
}

java::Array<int32_t> LogfileScanner::zzUnpackAttribute() {
    java::Array<int32_t> result = java::Array<int32_t>(19);
    int32_t offset = java::fr_num(0);
    (java::fr_assign(offset, LogfileScanner::zzUnpackAttribute(LogfileScanner::ZZ_ATTRIBUTE_PACKED_0, java::fr_num(offset), result)));
    return result;
}

int32_t LogfileScanner::zzUnpackAttribute(QString packed, int32_t offset, java::Array<int32_t> result) {
    int32_t i = java::fr_num(0);
    int32_t j = java::fr_num(offset);
    int32_t l = java::fr_num(packed.length());
    while ((java::fr_cmp(i, l) < 0)) {
            int32_t count = java::fr_num(static_cast<int32_t>(packed.at(i++).unicode()));
            int32_t value = java::fr_num(static_cast<int32_t>(packed.at(i++).unicode()));
            do             (java::fr_assign(result[j++], value)); while ((java::fr_cmp(--count, 0) > 0));
        }
    return java::fr_num(j);
}

java::Array<int32_t> LogfileScanner::zzUnpackCMap(QString packed) {
    java::Array<int32_t> map = java::Array<int32_t>(0x10000);
    int32_t i = java::fr_num(0);
    int32_t j = java::fr_num(0);
    while ((java::fr_cmp(i, 54) < 0)) {
            int32_t count = java::fr_num(static_cast<int32_t>(packed.at(i++).unicode()));
            int32_t value = java::fr_num(static_cast<int32_t>(packed.at(i++).unicode()));
            do             (java::fr_assign(map[j++], value)); while ((java::fr_cmp(--count, 0) > 0));
        }
    return map;
}

bool LogfileScanner::zzRefill() {
    if ((java::fr_cmp(this->zzStartRead, 0) > 0)) {
        java::arraycopy(this->zzBuffer, this->zzStartRead, this->zzBuffer, 0, (this->zzEndRead - this->zzStartRead));
        (this->zzEndRead -= this->zzStartRead);
        (this->zzCurrentPos -= this->zzStartRead);
        (this->zzMarkedPos -= this->zzStartRead);
        (this->zzPushbackPos -= this->zzStartRead);
        (java::fr_assign(this->zzStartRead, 0));
    }
    if ((java::fr_cmp(this->zzCurrentPos, zzBuffer.length) >= 0)) {
        java::Array<int32_t> newBuffer = java::Array<int32_t>((this->zzCurrentPos * 2));
        java::arraycopy(this->zzBuffer, 0, newBuffer, 0, zzBuffer.length);
        (java::fr_assign(this->zzBuffer, newBuffer));
    }
    int32_t numRead = java::fr_num(zzReader->read(this->zzBuffer, this->zzEndRead, (zzBuffer.length - this->zzEndRead)));
    if ((java::fr_cmp(numRead, 0) < 0)) {
        return java::fr_num(true);
    } else {
        (this->zzEndRead += numRead);
        return java::fr_num(false);
    }
}

void LogfileScanner::yyclose() {
    (java::fr_assign(this->zzAtEOF, true));
    (java::fr_assign(this->zzEndRead, this->zzStartRead));
    if ((!java::fr_eq(this->zzReader, nullptr)))     zzReader->close();
}

void LogfileScanner::yyreset(java::io::Reader* reader) {
    (java::fr_assign(this->zzReader, reader));
    (java::fr_assign(this->zzAtBOL, true));
    (java::fr_assign(this->zzAtEOF, false));
    (java::fr_assign(this->zzEndRead, (java::fr_assign(this->zzStartRead, 0))));
    (java::fr_assign(this->zzCurrentPos, (java::fr_assign(this->zzMarkedPos, (java::fr_assign(this->zzPushbackPos, 0))))));
    (java::fr_assign(this->yyline, (java::fr_assign(this->yychar, (java::fr_assign(this->yycolumn, 0))))));
    (java::fr_assign(this->zzLexicalState, this->YYINITIAL));
}

int32_t LogfileScanner::yystate() {
    return java::fr_num(this->zzLexicalState);
}

void LogfileScanner::yybegin(int32_t newState) {
    (java::fr_assign(this->zzLexicalState, newState));
}

QString LogfileScanner::yytext() {
    return java::lang::qstring_from(this->zzBuffer, this->zzStartRead, (this->zzMarkedPos - this->zzStartRead));
}

int32_t LogfileScanner::yycharat(int32_t pos) {
    return java::fr_num(this->zzBuffer[(this->zzStartRead + pos)]);
}

int32_t LogfileScanner::yylength() {
    return java::fr_num((this->zzMarkedPos - this->zzStartRead));
}

void LogfileScanner::zzScanError(int32_t errorCode) {
    QString message;
    try {
    (java::fr_assign(message, this->ZZ_ERROR_MSG[errorCode]));
    } catch (java::lang::ArrayIndexOutOfBoundsException* e) {
    (java::fr_assign(message, this->ZZ_ERROR_MSG[this->ZZ_UNKNOWN_ERROR]));
    }
    throw new java::lang::Error(message);
}

void LogfileScanner::yypushback(int32_t number) {
    if ((java::fr_cmp(number, this->yylength()) > 0))     this->zzScanError(java::fr_num(this->ZZ_PUSHBACK_2BIG));
    (this->zzMarkedPos -= number);
}

java::lang::Object* LogfileScanner::next_token() {
    int32_t zzInput;
    int32_t zzAction;
    int32_t zzCurrentPosL;
    int32_t zzMarkedPosL;
    int32_t zzEndReadL = java::fr_num(this->zzEndRead);
    java::Array<int32_t> zzBufferL = this->zzBuffer;
    java::Array<int32_t> zzCMapL = this->ZZ_CMAP;
    java::Array<int32_t> zzTransL = this->ZZ_TRANS;
    java::Array<int32_t> zzRowMapL = this->ZZ_ROWMAP;
    java::Array<int32_t> zzAttrL = this->ZZ_ATTRIBUTE;
    while (true) {
            (java::fr_assign(zzMarkedPosL, this->zzMarkedPos));
            (java::fr_assign(zzAction, -1));
            (java::fr_assign(zzCurrentPosL, (java::fr_assign(this->zzCurrentPos, (java::fr_assign(this->zzStartRead, zzMarkedPosL))))));
            (java::fr_assign(this->zzState, this->zzLexicalState));
{
                while (true) {
                        if ((java::fr_cmp(zzCurrentPosL, zzEndReadL) < 0))                         (java::fr_assign(zzInput, zzBufferL[zzCurrentPosL++])); else                         if (this->zzAtEOF) {
                            (java::fr_assign(zzInput, this->YYEOF));
                            break;
                        } else {
                            (java::fr_assign(this->zzCurrentPos, zzCurrentPosL));
                            (java::fr_assign(this->zzMarkedPos, zzMarkedPosL));
                            bool eof = java::fr_num(this->zzRefill());
                            (java::fr_assign(zzCurrentPosL, this->zzCurrentPos));
                            (java::fr_assign(zzMarkedPosL, this->zzMarkedPos));
                            (java::fr_assign(zzBufferL, this->zzBuffer));
                            (java::fr_assign(zzEndReadL, this->zzEndRead));
                            if (eof) {
                                (java::fr_assign(zzInput, this->YYEOF));
                                break;
                            } else {
                                (java::fr_assign(zzInput, zzBufferL[zzCurrentPosL++]));
                            }
                        }
                        int32_t zzNext = java::fr_num(zzTransL[(zzRowMapL[this->zzState] + zzCMapL[zzInput])]);
                        if (java::fr_eq(zzNext, -1))                         break;
                        (java::fr_assign(this->zzState, zzNext));
                        int32_t zzAttributes = java::fr_num(zzAttrL[this->zzState]);
                        if (java::fr_eq((zzAttributes & 1), 1)) {
                            (java::fr_assign(zzAction, this->zzState));
                            (java::fr_assign(zzMarkedPosL, zzCurrentPosL));
                            if (java::fr_eq((zzAttributes & 8), 8))                             break;
                        }
                    }
            }
            (java::fr_assign(this->zzMarkedPos, zzMarkedPosL));
            {
              auto __fr_sw = ((((java::fr_cmp(zzAction, 0) < 0)) ? (zzAction) : (this->ZZ_ACTION[zzAction])));
              switch (__fr_sw) {
              case 3: {
{
                return java::narrow<java::lang::Object*>(this->yytext());
            }
                            }
                break;
              case 6: {

                            }
                break;
              case 4: {
{
                return java::narrow<java::lang::Object*>(java::lang::Integer::valueOf(this->yytext()));
            }
                            }
                break;
              case 7: {

                            }
                break;
              case 2: {
{

            }
                            }
                break;
              case 8: {

                            }
                break;
              case 5: {
{
                return java::narrow<java::lang::Object*>(java::lang::Double::valueOf(this->yytext()));
            }
                            }
                break;
              case 9: {

                            }
                break;
              case 1: {
{
                throw new java::lang::Error(((QString::fromUtf8("\x49\x6c\x6c\x65\x67\x61\x6c\x20\x63\x68\x61\x72\x61\x63\x74\x65\x72\x20\x3c", 19) + this->yytext()) + QString::fromUtf8("\x3e", 1)));
            }
                            }
                break;
              case 10: {

                            }
                break;
              default: {
            if ((java::fr_eq(zzInput, this->YYEOF) && java::fr_eq(this->zzStartRead, this->zzCurrentPos))) {
                (java::fr_assign(this->zzAtEOF, true));
                return nullptr;
            } else {
                this->zzScanError(java::fr_num(this->ZZ_NO_MATCH));
            }
                            }
                break;
              }
            }
        }
}
}
