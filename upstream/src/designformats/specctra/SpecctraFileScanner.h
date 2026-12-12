#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "designformats/specctra/Scanner.h"
namespace designformats { namespace specctra {
class SpecctraFileScanner : public virtual java::lang::Object, public virtual designformats::specctra::Scanner {
public:
    static constexpr int32_t YYEOF = -1;
    static constexpr int32_t ZZ_BUFFERSIZE = 16384;
    static constexpr int32_t COMPONENT_NAME = 5;
    static constexpr int32_t IGNORE_QUOTE = 7;
    static constexpr int32_t YYINITIAL = 0;
    static constexpr int32_t SPEC_CHAR = 6;
    static constexpr int32_t LAYER_NAME = 4;
    static constexpr int32_t STRING2 = 2;
    static constexpr int32_t STRING1 = 1;
    static constexpr int32_t NAME = 3;
    static QString ZZ_CMAP_PACKED;
    static java::Array<int32_t> ZZ_CMAP;
    static java::Array<int32_t> ZZ_ACTION;
    static QString ZZ_ACTION_PACKED_0;
    static java::Array<int32_t> zzUnpackAction();
    static int32_t zzUnpackAction(QString packed, int32_t offset, java::Array<int32_t> result);
    static java::Array<int32_t> ZZ_ROWMAP;
    static QString ZZ_ROWMAP_PACKED_0;
    static java::Array<int32_t> zzUnpackRowMap();
    static int32_t zzUnpackRowMap(QString packed, int32_t offset, java::Array<int32_t> result);
    static java::Array<int32_t> ZZ_TRANS;
    static QString ZZ_TRANS_PACKED_0;
    static java::Array<int32_t> zzUnpackTrans();
    static int32_t zzUnpackTrans(QString packed, int32_t offset, java::Array<int32_t> result);
    static constexpr int32_t ZZ_UNKNOWN_ERROR = 0;
    static constexpr int32_t ZZ_NO_MATCH = 1;
    static constexpr int32_t ZZ_PUSHBACK_2BIG = 2;
    static java::Array<QString> ZZ_ERROR_MSG;
    static java::Array<int32_t> ZZ_ATTRIBUTE;
    static QString ZZ_ATTRIBUTE_PACKED_0;
    static java::Array<int32_t> zzUnpackAttribute();
    static int32_t zzUnpackAttribute(QString packed, int32_t offset, java::Array<int32_t> result);
    java::io::Reader* zzReader = nullptr;
    int32_t zzState = 0;
    int32_t zzLexicalState = 0;
    java::Array<int32_t> zzBuffer{};
    int32_t zzMarkedPos = 0;
    int32_t zzPushbackPos = 0;
    int32_t zzCurrentPos = 0;
    int32_t zzStartRead = 0;
    int32_t zzEndRead = 0;
    int32_t yyline = 0;
    int32_t yychar = 0;
    int32_t yycolumn = 0;
    bool zzAtBOL = false;
    bool zzAtEOF = false;
    java::lang::StringBuilder* string = nullptr;
    SpecctraFileScanner(java::io::Reader* in);
    SpecctraFileScanner(java::io::InputStream* in);
    static java::Array<int32_t> zzUnpackCMap(QString packed);
    virtual bool zzRefill();
    virtual void yyclose();
    virtual void yyreset(java::io::Reader* reader);
    virtual int32_t yystate();
    virtual void yybegin(int32_t newState);
    virtual QString yytext();
    virtual int32_t yycharat(int32_t pos);
    virtual int32_t yylength();
    virtual void zzScanError(int32_t errorCode);
    virtual void yypushback(int32_t number);
    virtual java::lang::Object* next_token();
    using designformats::specctra::Scanner::yybegin;
    using designformats::specctra::Scanner::next_token;
    SpecctraFileScanner();
    virtual ~SpecctraFileScanner() = default;
};
}}
