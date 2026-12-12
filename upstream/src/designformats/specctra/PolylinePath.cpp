#include "designformats/specctra/PolylinePath.h"
#include "designformats/specctra/fr_package.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"
#include "geometry/planar/Shape.h"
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

namespace designformats { namespace specctra {
PolylinePath::PolylinePath(designformats::specctra::Layer* p_layer, double p_width, java::Array<double> p_corner_arr) : designformats::specctra::Path(p_layer, p_width, p_corner_arr) {

}

void PolylinePath::write_scope(datastructures::IndentFileWriter* p_file, datastructures::IdentifierType* p_identifier) {
    p_file->start_scope();
    p_file->write(QString::fromUtf8("\x70\x6f\x6c\x79\x6c\x69\x6e\x65\x5f\x70\x61\x74\x68\x20", 14));
    p_identifier->write(this->layer->name, java::narrow<java::io::OutputStreamWriter*>(p_file));
    p_file->write(QString::fromUtf8("\x20", 1));
    p_file->write(java::lang::Double::toString(this->width));
    int32_t line_count = java::fr_num((coordinate_arr.length / 4));
    for (int32_t i = 0; (java::fr_cmp(i, line_count) < 0); ++i) {
        p_file->new_line();
        for (int32_t j = 0; (java::fr_cmp(j, 4) < 0); ++j) {
            p_file->write(java::lang::Double::toString(coordinate_arr[((4 * i) + j)]));
            p_file->write(QString::fromUtf8("\x20", 1));
        }
    }
    p_file->end_scope();
}

void PolylinePath::write_scope_int(datastructures::IndentFileWriter* p_file, datastructures::IdentifierType* p_identifier) {
    p_file->start_scope();
    p_file->write(QString::fromUtf8("\x70\x6f\x6c\x79\x6c\x69\x6e\x65\x5f\x70\x61\x74\x68\x20", 14));
    p_identifier->write(this->layer->name, java::narrow<java::io::OutputStreamWriter*>(p_file));
    p_file->write(QString::fromUtf8("\x20", 1));
    p_file->write(java::lang::Double::toString(this->width));
    int32_t line_count = java::fr_num((coordinate_arr.length / 4));
    for (int32_t i = 0; (java::fr_cmp(i, line_count) < 0); ++i) {
        p_file->new_line();
        for (int32_t j = 0; (java::fr_cmp(j, 4) < 0); ++j) {
            java::lang::Integer* curr_coor = java::lang::Integer::valueOf(java::fr_num(static_cast<int32_t>(java::lang::Math::round(coordinate_arr[((4 * i) + j)]))));
            p_file->write(curr_coor->toString());
            p_file->write(QString::fromUtf8("\x20", 1));
        }
    }
    p_file->end_scope();
}

geometry::planar::Shape* PolylinePath::transform_to_board_rel(designformats::specctra::CoordinateTransform* p_coordinate_transform) {
    java::lang::System::out.println(QString::fromUtf8("\x50\x6f\x6c\x79\x6c\x69\x6e\x65\x50\x61\x74\x68\x2e\x74\x72\x61\x6e\x73\x66\x6f\x72\x6d\x5f\x74\x6f\x5f\x62\x6f\x61\x72\x64\x5f\x72\x65\x6c\x20\x6e\x6f\x74\x20\x69\x6d\x70\x6c\x65\x6d\x65\x6e\x74\x65\x64", 51));
    return nullptr;
}

geometry::planar::Shape* PolylinePath::transform_to_board(designformats::specctra::CoordinateTransform* p_coordinate_transform) {
    java::lang::System::out.println(QString::fromUtf8("\x50\x6f\x6c\x79\x6c\x69\x6e\x65\x50\x61\x74\x68\x2e\x74\x72\x61\x6e\x73\x66\x6f\x72\x6d\x5f\x74\x6f\x5f\x62\x6f\x61\x72\x64\x5f\x72\x65\x6c\x20\x6e\x6f\x74\x20\x69\x6d\x70\x6c\x65\x6d\x65\x6e\x74\x65\x64", 51));
    return nullptr;
}

designformats::specctra::Rectangle* PolylinePath::bounding_box() {
    java::lang::System::out.println(QString::fromUtf8("\x50\x6f\x6c\x79\x6c\x69\x6e\x65\x50\x61\x74\x68\x2e\x62\x6f\x75\x6e\x64\x69\x6e\x67\x62\x6f\x78\x20\x6e\x6f\x74\x20\x69\x6d\x70\x6c\x65\x6d\x65\x6e\x74\x65\x64", 40));
    return nullptr;
}
}}
