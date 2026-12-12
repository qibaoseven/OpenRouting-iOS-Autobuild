#include "board/ItemIdNoGenerator.h"
#include "board/fr_package.h"
#include "datastructures/IdNoGenerator.h"
#include "rules/Nets.h"
#include "rules/ClearanceMatrix.h"
#include "rules/BoardRules.h"
#include "rules/NetClass.h"
#include "board/Layer.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Circle.h"
#include "geometry/planar/Simplex.h"
#include "geometry/planar/Polygon.h"
#include "datastructures/ArrayStack.h"
#include "library/BoardLibrary.h"
#include "library/Padstacks.h"
#include "library/Packages.h"
#include "library/Package.h"
#include "interactive/AutorouteSettings.h"

namespace board {
int32_t ItemIdNoGenerator::c_max_id_no = (java::lang::Integer::MAX_VALUE / 2);

ItemIdNoGenerator::ItemIdNoGenerator() {
    this->last_generated_id_no = 0;

}

int32_t ItemIdNoGenerator::new_no() {
    if ((java::fr_cmp(this->last_generated_id_no, this->c_max_id_no) >= 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x49\x64\x4e\x6f\x47\x65\x6e\x65\x72\x61\x74\x6f\x72\x3a\x20\x64\x61\x6e\x67\x65\x72\x20\x6f\x66\x20\x6f\x76\x65\x72\x66\x6c\x6f\x77\x2c\x20\x70\x6c\x65\x61\x73\x65\x20\x72\x65\x67\x65\x6e\x65\x72\x61\x74\x65\x20\x69\x64\x20\x6e\x75\x6d\x62\x65\x72\x73\x20\x66\x72\x6f\x6d\x20\x73\x63\x72\x61\x74\x63\x68\x21", 77));
    }
    ++this->last_generated_id_no;
    return java::fr_num(this->last_generated_id_no);
}

int32_t ItemIdNoGenerator::max_generated_no() {
    return java::fr_num(this->last_generated_id_no);
}
}
