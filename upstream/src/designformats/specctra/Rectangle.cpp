#include "designformats/specctra/Rectangle.h"
#include "designformats/specctra/fr_package.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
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
Rectangle::Rectangle(designformats::specctra::Layer* p_layer, java::Array<double> p_coor) : designformats::specctra::Shape(p_layer) {
    (java::fr_assign(this->coor, p_coor));
}

designformats::specctra::Rectangle* Rectangle::bounding_box() {
    return java::narrow<designformats::specctra::Rectangle*>(this);
}

designformats::specctra::Rectangle* Rectangle::union_(designformats::specctra::Rectangle* p_other) {
    java::Array<double> result_coor = java::Array<double>(4);
    (java::fr_assign(result_coor[0], java::lang::Math::min(this->coor[0], p_other->coor[0])));
    (java::fr_assign(result_coor[1], java::lang::Math::min(this->coor[1], p_other->coor[1])));
    (java::fr_assign(result_coor[2], java::lang::Math::max(this->coor[2], p_other->coor[2])));
    (java::fr_assign(result_coor[3], java::lang::Math::max(this->coor[3], p_other->coor[3])));
    return java::narrow<designformats::specctra::Rectangle*>(new designformats::specctra::Rectangle(this->layer, result_coor));
}

geometry::planar::Shape* Rectangle::transform_to_board_rel(designformats::specctra::CoordinateTransform* p_coordinate_transform) {
    java::Array<int32_t> box_coor = java::Array<int32_t>(4);
    for (int32_t i = 0; (java::fr_cmp(i, 4) < 0); ++i) {
        (java::fr_assign(box_coor[i], static_cast<int32_t>(java::lang::Math::round(p_coordinate_transform->dsn_to_board(this->coor[i])))));
    }
    geometry::planar::IntBox* result = nullptr;
    if ((java::fr_cmp(box_coor[1], box_coor[3]) <= 0)) {
        (java::fr_assign(result, new geometry::planar::IntBox(box_coor[0], box_coor[1], box_coor[2], box_coor[3])));
    } else {
        (java::fr_assign(result, new geometry::planar::IntBox(box_coor[0], box_coor[3], box_coor[2], box_coor[1])));
    }
    return java::narrow<geometry::planar::Shape*>(result);
}

geometry::planar::Shape* Rectangle::transform_to_board(designformats::specctra::CoordinateTransform* p_coordinate_transform) {
    java::Array<double> curr_point = java::Array<double>(2);
    (java::fr_assign(curr_point[0], java::lang::Math::min(this->coor[0], this->coor[2])));
    (java::fr_assign(curr_point[1], java::lang::Math::min(this->coor[1], this->coor[3])));
    geometry::planar::FloatPoint* lower_left = java::narrow<geometry::planar::FloatPoint*>(p_coordinate_transform->dsn_to_board(curr_point));
    (java::fr_assign(curr_point[0], java::lang::Math::max(this->coor[0], this->coor[2])));
    (java::fr_assign(curr_point[1], java::lang::Math::max(this->coor[1], this->coor[3])));
    geometry::planar::FloatPoint* upper_right = java::narrow<geometry::planar::FloatPoint*>(p_coordinate_transform->dsn_to_board(curr_point));
    return java::narrow<geometry::planar::Shape*>(new geometry::planar::IntBox(lower_left->round(), upper_right->round()));
}

void Rectangle::write_scope(datastructures::IndentFileWriter* p_file, datastructures::IdentifierType* p_identifier) {
    p_file->new_line();
    p_file->write(QString::fromUtf8("\x28\x72\x65\x63\x74\x20", 6));
    p_identifier->write(this->layer->name, java::narrow<java::io::OutputStreamWriter*>(p_file));
    for (int32_t i = 0; (java::fr_cmp(i, coor.length) < 0); ++i) {
        p_file->write(QString::fromUtf8("\x20", 1));
        p_file->write(java::lang::Double::toString(this->coor[i]));
    }
    p_file->write(QString::fromUtf8("\x29", 1));
}

void Rectangle::write_scope_int(datastructures::IndentFileWriter* p_file, datastructures::IdentifierType* p_identifier) {
    p_file->new_line();
    p_file->write(QString::fromUtf8("\x28\x72\x65\x63\x74\x20", 6));
    p_identifier->write(this->layer->name, java::narrow<java::io::OutputStreamWriter*>(p_file));
    for (int32_t i = 0; (java::fr_cmp(i, coor.length) < 0); ++i) {
        p_file->write(QString::fromUtf8("\x20", 1));
        java::lang::Integer* curr_coor = java::lang::Integer::valueOf(java::fr_num(static_cast<int32_t>(java::lang::Math::round(this->coor[i]))));
        p_file->write(curr_coor->toString());
    }
    p_file->write(QString::fromUtf8("\x29", 1));
}
}}
